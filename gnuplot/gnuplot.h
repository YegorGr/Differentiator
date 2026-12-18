#pragma once

#include "differ.h"

struct len_t 
{
    double val_min;
    double val_max;
};

struct names_t
{
    const char* dat_name;
    const char* gp_name;
    const char* png_name;   
};

struct ptr_tree_t
{
    node_t* func_tree;
    node_t* diff_tree;
    node_t* taylor_tree;
};

struct gnuplot_t
{
    names_t    name;
    ptr_tree_t ptr_tree;
    len_t      x_section;
    len_t      y_section;

    char   diff_var;
    size_t count_of_coords;
};

err_t GnuplotDump (gnuplot_t* gnuplot);
