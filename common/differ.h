#pragma once 

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include <string.h>
#include <ctype.h>

#ifdef LATEX
    #define ON_LATEX(...)   __VA_ARGS__
    #define LATEX_PARAM     , FILE* tex
    #define LATEX_ARG(tex)  , (tex)
#else
    #define ON_LATEX(...)
    #define LATEX_PARAM
    #define LATEX_ARG(tex)
#endif

#define _VAR(x, out)        NewVar(x, (out))
#define _NUM(n, out)        NewNum(n, (out))

#define _ADD(a, b, out)     NewOp(ADD,  (a), (b), (out))
#define _SUB(a, b, out)     NewOp(SUB,  (a), (b), (out))
#define _MULL(a, b, out)    NewOp(MULL, (a), (b), (out))
#define _DIV(a, b, out)     NewOp(DIV,  (a), (b), (out))

#define _SIN(arg, out)      NewOp(SIN, nullptr, (arg), (out))
#define _COS(arg, out)      NewOp(COS, nullptr, (arg), (out))
#define _LN(arg, out)       NewOp(LN,  nullptr, (arg), (out))
 
#define _POW(a, b, out)     NewOp(POW, (a), (b), (out))

#define _RCL(node, cur, status) ReplaceChild((node), (cur->left), (cur->right), (status))
#define _RCR(node, cur, status) ReplaceChild((node), (cur->right), (cur->left), (status))
#define _IS_NUL(cur)            IsNum((cur), 0.0)
#define _IS_ONE(cur)            IsNum((cur), 1.0)
#define _RN(value)              ReplaceNum((node), (value), (status))

#define _CPY(n, out)        CopyNode((n), (out))
#define _DIF(n, out)        Diff((n), diff_var, (out) LATEX_ARG(tex))

//TODO - DSL to si,plify
//TODO - taylor
//TODO / grafics on one page (произвдная, тейлор, сама функция)
//TODO - one more time (частные случаи)

const int MAX_VARS   = 8;
const int MAX_BUFFER = 256;
const double EPSILON = 1e-7;

struct value_name
{
    char   name;     
    double value;
};

struct var_array_t
{
    value_name  items [MAX_VARS];
    int         count;
};

enum type_n 
{
    OP,
    NUM,
    VAR,
};

enum cmd_n
{
    ADD,
    SUB,
    MULL,
    DIV,
    POW,
    SIN,
    COS,
    LN,
};

union val_t
{
    double num;
    cmd_n  op;
    char   var;
};

struct node_t 
{
    type_n  type;
    val_t   value;
    node_t* left;
    node_t* right;
};

struct parser_t
{
    const char* str;
    size_t      pos;
};

enum err_t
{
    DIFF_OK = 0,
    DIFF_ERR_NO_MEMORY,
    DIFF_ERR_NULL_PTR,
    DIFF_ERR_SAME_CHILD,
    DIFF_ERR_BAD_TYPE,
    DIFF_ERR_BAD_OP,
    DIFF_ERR_FILE,
    DIFF_ERR_SYNTAX,
    DIFF_ERR_NO_VAR,
    DIFF_ERR_VAR_OVERFLOW,
    DIFF_ERR_DIV_ZERO,
    DIFF_ERR_SYSTEM,
};

const char* ErrToStr (err_t err);

err_t NewNode     (type_n type, val_t value, node_t* left_node, node_t* right_node, node_t** out);
void  DestroyNode (node_t* node);
err_t CopyNode    (const node_t* node, node_t** out);

err_t NewNum (double num, node_t** out);
err_t NewVar (char var,   node_t** out);
err_t NewOp  (cmd_n op, node_t* left, node_t* right, node_t** out);

err_t DumpToFile  (const node_t* node, const char* filename);
err_t DumpInfix   (const node_t* node, FILE* out);
err_t PrintOp     (const node_t* node, FILE* out);

void  GraphDumpPreable (FILE* dot);
err_t GraphDump        (const node_t* root, const char* name_dot, const char* name_png);
void  DumpNodeDot      (const node_t* node, FILE* dot);

err_t Diff    (const node_t* node, char diff_var, node_t** out LATEX_PARAM);
err_t DiffAdd (const node_t* node, char diff_var, node_t** out LATEX_PARAM);
err_t DiffSub (const node_t* node, char diff_var, node_t** out LATEX_PARAM);
err_t DiffMul (const node_t* node, char diff_var, node_t** out LATEX_PARAM);
err_t DiffDiv (const node_t* node, char diff_var, node_t** out LATEX_PARAM);
err_t DiffOp  (const node_t* node, char diff_var, node_t** out LATEX_PARAM);
err_t DiffPow (const node_t* node, char diff_var, node_t** out LATEX_PARAM);
err_t DiffLn  (const node_t* node, char diff_var, node_t** out LATEX_PARAM);

err_t DiffSin (const node_t* node, char diff_var, node_t** out LATEX_PARAM);
err_t DiffCos (const node_t* node, char diff_var, node_t** out LATEX_PARAM);
err_t DiffN   (const node_t* node, char diff_var, int order, node_t** out LATEX_PARAM);

err_t DiffChildren     (const node_t* node, char diff_var, node_t** left, node_t** right LATEX_PARAM);
err_t BuildCrossTerms  (const node_t* node, char diff_var, node_t** left_term, node_t** right_term LATEX_PARAM);
err_t BuildRightSquare (const node_t* node, node_t** out LATEX_PARAM);

const char* OpToStr  (cmd_n oper);

bool  IsNum          (const node_t* node, double val);
bool  IsEqual        (double a, double b);
err_t ReplaceNum     (node_t** node, double val, bool* status);
err_t ReplaceChild   (node_t** node, node_t* delete_node, node_t* connect_node, bool* status);

err_t Simplify           (node_t** node LATEX_PARAM);
err_t SimplifyConst      (node_t** node, bool* status);
err_t SimplifyUnaryConst (node_t** node, bool* status);
err_t SimplifyBase       (node_t** node, bool* status);

err_t SetVar        (var_array_t* array, char name, double value);
err_t GetVar        (var_array_t* array, char name, double* out);

err_t SolverOp      (node_t* node, var_array_t* array, double* out);
err_t SolveTree     (node_t* node, var_array_t* array, double* out);

bool  IsUnaryOp     (cmd_n op);

err_t MakeTaylor (const node_t* node, char diff_var, double x0, int order, node_t** out);