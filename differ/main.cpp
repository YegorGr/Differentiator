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

    int order = 2; 
    if (err == DIFF_OK) err = DiffN(tree, 'x', order, &diff_tree);

    if (err == DIFF_OK) err = SetVar(&array, 'x', 0.5); 
    if (err == DIFF_OK) err = SolveTree(diff_tree, &array, &result);
    if (err == DIFF_OK) printf("Result: %g\n", result);

    if (err == DIFF_OK) err = GraphDump(diff_tree, "dump.dot", "dump.png");
    if (err == DIFF_OK) err = LatexDump(tree, diff_tree, order, "report.tex");
    if (err != DIFF_OK)
        fprintf(stderr, "Error: %s\n", ErrToStr(err));

    DestroyNode(tree);
    DestroyNode(diff_tree);
    free(fileinfo.buffer);

    return err == DIFF_OK ? 0 : 1;
}