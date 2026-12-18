#include "differ.h"
#include "fileinfo.h"
#include "parser.h"
#include "texfunc.h"

int main (int argc, const char* argv[])
{
    var_array_t array = {};

    file_info fileinfo  = {};
    err_open_t err_open = GetFileInfo(argc, argv, &fileinfo);

    if (err_open != OPEN_OK)
        free(fileinfo.buffer);

    if (fileinfo.buffer == nullptr)
    {
        fprintf(stderr, "Cannot read input file\n");
        return 1;
    }

    const char* string = fileinfo.buffer;
    node_t* tree       = nullptr;
    node_t* diff_tree  = nullptr;
    double  result     = 0.0;

    err_t err = GetG(&string, &tree);

    ON_LATEX(
        FILE* tex = LatexBegin("latexDUMP.tex");
        LatexTitlePage(tex);
        if (err == DIFF_OK)
            LatexAddStep(tex, tree, "Исходное выражение:");
    )

    int order = 1; 
    if (err == DIFF_OK) err = DiffN(tree, 'x', order, &diff_tree LATEX_ARG(tex));

    if (err == DIFF_OK) err = SetVar(&array, 'x', 0.5); 
    if (err == DIFF_OK) err = SolveTree(diff_tree, &array, &result);
    if (err == DIFF_OK) printf("Result: %g\n", result);

    if (err == DIFF_OK) err = GraphDump(diff_tree, "dump.dot", "dump.png");

    ON_LATEX(
        LatexAddStep(tex, diff_tree, "Итоговая упрощённая производная:");
        LatexEnd(tex, "latexDUMP.tex");
    )
    
    if (err != DIFF_OK)
        fprintf(stderr, "Error: %s\n", ErrToStr(err));

    DestroyNode(tree);
    DestroyNode(diff_tree);
    free(fileinfo.buffer);

    return err == DIFF_OK ? 0 : 1;
}