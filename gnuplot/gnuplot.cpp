#include "gnuplot.h"

static double WriteValue (FILE* file, node_t* tree, var_array_t* vars)
{
    double value = 0.0;

    if (tree == nullptr || SolveTree(tree, vars, &value) != DIFF_OK || !isfinite(value))
    {
        fprintf(file, " %11s", "NaN");
        return NAN;
    }

    fprintf(file, " %11.6f", value);
    return value;
}

static void WriteHeader (FILE* file)
{
    assert(file);
    fprintf(file, "# %9s %11s %11s %11s\n",
                  "x", "f(x)", "taylor 1", "taylor 2");
}

static void UpdateYBounds (double y_val, len_t* y_bounds)
{
    if (y_val < y_bounds->val_min) y_bounds->val_min = y_val;
    if (y_val > y_bounds->val_max) y_bounds->val_max = y_val;
}

static void WriteRow (FILE* file, gnuplot_t* gnuplot, double current_x,
                      var_array_t* vars, len_t* y_bounds)
{
    SetVar(vars, gnuplot->diff_var, current_x);
    fprintf(file, "%11.6f", current_x);

    double y_func = WriteValue(file, gnuplot->ptr_tree.func_tree, vars);
    UpdateYBounds(y_func, y_bounds);

    WriteValue(file, gnuplot->ptr_tree.diff_tree,    vars);
    WriteValue(file, gnuplot->ptr_tree.taylor_tree,  vars);

    fprintf(file, "\n");
}

static err_t WriteCoords (gnuplot_t* gnuplot)
{
    assert(gnuplot);

    FILE* file = fopen(gnuplot->name.dat_name, "w");
    if (file == nullptr) return DIFF_ERR_FILE;

    WriteHeader(file);

    double x_min   = gnuplot->x_section.val_min;
    double x_max   = gnuplot->x_section.val_max;
    double delta_x = (x_max - x_min) / (double)(gnuplot->count_of_coords - 1);

    var_array_t vars     = {};
    len_t       y_bounds = {};
    y_bounds.val_min     =  INFINITY;
    y_bounds.val_max     = -INFINITY;

    for (size_t i = 0; i < gnuplot->count_of_coords; i++)
    {
        double current_x = x_min + delta_x * i;
        WriteRow(file, gnuplot, current_x, &vars, &y_bounds);
    }

    fclose(file);

    gnuplot->y_section.val_max = y_bounds.val_max;
    gnuplot->y_section.val_min = y_bounds.val_min;

    return DIFF_OK;
}

static err_t WriteScript (const gnuplot_t* gnuplot)
{
    assert(gnuplot);

    FILE* gp = fopen(gnuplot->name.gp_name, "w");
    if (gp == nullptr) return DIFF_ERR_FILE;

    fprintf(gp,
            "set encoding utf8\n"
            "set terminal pngcairo size 1200,800 enhanced font 'Arial,12'\n"
            "set output '%s'\n"
            "set title \"f(x), Taylor 1, Taylor 2 (target)\"\n"
            "set xlabel '%c'\n"
            "set ylabel 'y'\n"
            "set grid\n"
            "set zeroaxis linecolor rgb '#444444' linewidth 1.0\n"
            "set key top left box opaque\n"
            "set xrange [%.6f:%.6f]\n"
            "set yrange [%.6f:%.6f]\n"
            "plot '%s' using 1:2 with lines linewidth 2.5 linecolor rgb '#1f77b4' title 'f(x)', \\\n"
            "     ''   using 1:3 with lines linewidth 2.0 linecolor rgb '#d62728' title 'Taylor 1', \\\n"
            "     ''   using 1:4 with lines linewidth 2.0 dashtype 2 linecolor rgb '#2ca02c' title 'Taylor 2'\n"
            "unset output\n",
            gnuplot->name.png_name,
            gnuplot->diff_var,
            gnuplot->x_section.val_min, gnuplot->x_section.val_max,
            gnuplot->y_section.val_min, gnuplot->y_section.val_max,
            gnuplot->name.dat_name);

    fclose(gp);
    return DIFF_OK;
}

err_t GnuplotDump (gnuplot_t* gnuplot)
{
    assert(gnuplot);

    err_t err = WriteCoords(gnuplot);
    if (err != DIFF_OK) return err;

    err = WriteScript(gnuplot);
    if (err != DIFF_OK) return err;

    char cmd[MAX_BUFFER] = {};
    snprintf(cmd, sizeof(cmd), "gnuplot \"%s\"", gnuplot->name.gp_name);

    return (system(cmd) == 0) ? DIFF_OK : DIFF_ERR_SYSTEM;
}