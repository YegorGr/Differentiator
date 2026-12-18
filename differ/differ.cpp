#include "differ.h"
#include "texfunc.h"

#ifdef LATEX
    #include "texfunc.h"
#endif

const char* ErrToStr (err_t err)
{
    switch (err)
    {
        case DIFF_OK:               return "ok";
        case DIFF_ERR_NO_MEMORY:    return "no memory";
        case DIFF_ERR_NULL_PTR:     return "unexpected null pointer";
        case DIFF_ERR_SAME_CHILD:   return "same node used as left and right child";
        case DIFF_ERR_BAD_TYPE:     return "unknown node type";
        case DIFF_ERR_BAD_OP:       return "unknown operation";
        case DIFF_ERR_FILE:         return "cannot open file";
        case DIFF_ERR_SYNTAX:       return "syntax error in expression";
        case DIFF_ERR_NO_VAR:       return "no such variable";
        case DIFF_ERR_VAR_OVERFLOW: return "variable array overflow";
        case DIFF_ERR_DIV_ZERO:     return "division by zero";
        case DIFF_ERR_SYSTEM:       return "external command failed";
        default:                    return "unknown error";
    }
}

err_t NewNode (type_n type, val_t value, node_t* left_node, node_t* right_node, node_t** out)
{
    assert(out);
    *out = nullptr;

    if (left_node == right_node && left_node != nullptr)
        return DIFF_ERR_SAME_CHILD;

    node_t* ptr = (node_t*) calloc(1, sizeof(node_t));
    if (ptr == nullptr)
        return DIFF_ERR_NO_MEMORY;

    ptr->type  = type;
    ptr->value = value;
    ptr->left  = left_node;
    ptr->right = right_node;

    *out = ptr;
    return DIFF_OK;
}

err_t NewNum (double num, node_t** out)
{
    val_t value = {};
    value.num = num;
    return NewNode(NUM, value, nullptr, nullptr, out);
}

err_t NewVar (char var, node_t** out)
{
    val_t value = {};
    value.var = var;
    return NewNode(VAR, value, nullptr, nullptr, out);
}

err_t NewOp (cmd_n op, node_t* left, node_t* right, node_t** out)
{
    val_t value = {};
    value.op = op;
    return NewNode(OP, value, left, right, out);
}

err_t DumpToFile (const node_t* node, const char* filename)
{
    assert(filename);

    FILE* out = fopen(filename, "w");
    if (out == nullptr)
        return DIFF_ERR_FILE;

    err_t err = DumpInfix(node, out);
    fprintf(out, "$");

    fclose(out);
    return err;
}

err_t DumpInfix (const node_t* node, FILE* out)
{
    assert(out);

    if (node == nullptr)
        return DIFF_OK;

    switch (node->type)
    {
        case OP:
            return PrintOp(node, out);

        case NUM:
            fprintf(out, "%g", node->value.num);
            return DIFF_OK;

        case VAR:
            fprintf(out, "%c", node->value.var);
            return DIFF_OK;

        default:
            return DIFF_ERR_BAD_TYPE;
    }
}

err_t PrintOp (const node_t* node, FILE* out)
{
    assert(node);
    assert(out);

    const char* sym = OpToStr(node->value.op);
    if (sym == nullptr)
        return DIFF_ERR_BAD_OP;

    if (IsUnaryOp(node->value.op))
    {
        fprintf(out, "%s(", sym);
        err_t err = DumpInfix(node->right, out);
        fprintf(out, ")");
        return err;
    }

    fprintf(out, "(");

    err_t err = DumpInfix(node->left, out);
    if (err != DIFF_OK)
        return err;

    fprintf(out, "%s", sym);

    err = DumpInfix(node->right, out);
    if (err != DIFF_OK)
        return err;

    fprintf(out, ")"); // DSL macro

    return DIFF_OK;
}

const char* OpToStr (cmd_n oper)
{
    switch (oper)
    {
        case ADD:  return "+";
        case SUB:  return "-";
        case MULL: return "*";
        case DIV:  return "/";
        case POW:  return "^";
        case SIN:  return "sin";
        case COS:  return "cos";
        case LN:   return "ln";
        default:   return nullptr;
    }
}

void DestroyNode (node_t* node)
{
    if (node == nullptr)
        return;

    DestroyNode(node->left);
    DestroyNode(node->right);
    free(node);
}

err_t CopyNode (const node_t* node, node_t** out)
{
    assert(out);
    *out = nullptr;

    if (node == nullptr)
        return DIFF_OK;

    node_t* left  = nullptr;
    node_t* right = nullptr;

    err_t err = CopyNode(node->left, &left);
    if (err != DIFF_OK)
        return err;

    err = CopyNode(node->right, &right);
    if (err != DIFF_OK)
    {
        DestroyNode(left);
        return err;
    }

    err = NewNode(node->type, node->value, left, right, out);
    if (err != DIFF_OK)
    {
        DestroyNode(left);
        DestroyNode(right);
    }

    return err;
}

#ifdef DEBUG_DUMP
    #define PRINT_NODE(dot, node, color, type_str, val_fmt, val)                                \
        fprintf((dot), "    node_%p [shape=Mrecord, style=filled, fillcolor=\"%s\", "           \
                       "label=\"{ { %s | " val_fmt " } | Ptr: %p | "                            \
                       "{ <left> Ptr(L): %p | <right> Ptr(R): %p } }\"];\n",                    \
                       (node), (color), (type_str), (val), (node), (node->left), (node->right))
    #define PRINT_NODE_LABEL(dot, node_parent, node_connect)                                    \
        fprintf((dot), "    node_%p:left -> node_%p \n", (node_parent), (node_connect));
#else
    #define PRINT_NODE(dot, node, color, type_str, val_fmt, val)                                \
        fprintf((dot), "    node_%p [shape=Mrecord, style=filled, fillcolor=\"%s\", "           \
                       "label=\"{ %s | " val_fmt " }\"];\n", (node), (color), (type_str), (val))
    #define PRINT_NODE_LABEL(dot, node_parent, node_connect)                                    \
        fprintf((dot), "    node_%p -> node_%p \n", (node_parent), (node_connect));
#endif

void DumpNodeDot (const node_t* node, FILE* dot)
{
    if (node == nullptr)
        return;

    switch (node->type)
    {
        case OP:
            PRINT_NODE(dot, node, "#FFB3BA", "OP",  "%s", OpToStr(node->value.op));
            break;

        case NUM:
            PRINT_NODE(dot, node, "#BAFFC9", "NUM", "%g", node->value.num);
            break;

        case VAR:
            PRINT_NODE(dot, node, "#BAE1FF", "VAR", "%c", node->value.var);
            break;

        default:
            fprintf(dot, "    node_%p [shape=Mrecord, style=filled, fillcolor=\"#CCCCCC\", "
                         "label=\"UNKNOWN\"];\n", node);
            break;
    }

    if (node->left != nullptr)
    {
        DumpNodeDot(node->left, dot);
        PRINT_NODE_LABEL(dot, node, node->left);
    }

    if (node->right != nullptr)
    {
        DumpNodeDot(node->right, dot);
        PRINT_NODE_LABEL(dot, node, node->right);
    }
}

void GraphDumpPreable (FILE* dot)
{
    fprintf(dot, "digraph Tree {\n");
    fprintf(dot, "    rankdir=TB;\n");
    fprintf(dot, "    nodesep=0.5;\n");
    fprintf(dot, "    ranksep=0.8;\n");
    fprintf(dot, "    splines=curved;\n");
    fprintf(dot, "    node [fontname=\"Arial\"];\n");
}

err_t GraphDump (const node_t* root, const char* name_dot, const char* name_png)
{
    assert(name_dot);
    assert(name_png);

    FILE* dot = fopen(name_dot, "w");
    if (dot == nullptr)
        return DIFF_ERR_FILE;

    GraphDumpPreable(dot);
    DumpNodeDot(root, dot);

    fprintf(dot, "}\n");
    fclose(dot);

    char cmd[MAX_BUFFER] = {}; //TODO no stack
    snprintf(cmd, sizeof(cmd), "dot -Tpng %s -o %s", name_dot, name_png);

    if (system(cmd) != 0)
        return DIFF_ERR_SYSTEM;

    return DIFF_OK;
}

#define _DL(out) Diff(node->left,  diff_var, (out) LATEX_ARG(tex))
#define _DR(out) Diff(node->right, diff_var, (out) LATEX_ARG(tex))
#define _CL(out) CopyNode(node->left,  (out))
#define _CR(out) CopyNode(node->right, (out))

err_t Diff (const node_t* node, char diff_var, node_t** out LATEX_PARAM) // TODO named
{
    assert(out);
    *out = nullptr;

    if (node == nullptr)
        return DIFF_ERR_NULL_PTR;

    ON_LATEX(
        if (node->type == OP)
            LatexAddStep(tex, node, nullptr);
    )

    switch (node->type)
    {
        case NUM: return _NUM(0, out);
        case VAR: return _NUM(node->value.var == diff_var ? 1 : 0, out);
        case OP:  return DiffOp(node, diff_var, out LATEX_ARG(tex));

        default:
            return DIFF_ERR_BAD_TYPE;
    }
}

err_t DiffAdd (const node_t* node, char diff_var, node_t** out LATEX_PARAM)
{
    node_t* diff_left = nullptr;
    node_t* diff_right = nullptr;
    *out = nullptr;

    err_t err = _DL(&diff_left);
    if (err == DIFF_OK) err = _DR(&diff_right);
    if (err == DIFF_OK) err = _ADD(diff_left, diff_right, out);

    if (err != DIFF_OK)
    {
        DestroyNode(diff_left);
        DestroyNode(diff_right);
    }

    return err;
}

err_t DiffSub (const node_t* node, char diff_var, node_t** out LATEX_PARAM)
{
    node_t* diff_left = nullptr;
    node_t* diff_right = nullptr;
    *out = nullptr;

    err_t err = _DL(&diff_left);
    if (err == DIFF_OK) err = _DR(&diff_right);
    if (err == DIFF_OK) err = _SUB(diff_left, diff_right, out); //TODO new macro macro to macro

    if (err != DIFF_OK)
    {
        DestroyNode(diff_left);
        DestroyNode(diff_right);
    }

    return err;
}

err_t DiffChildren (const node_t* node, char diff_var, node_t** left, node_t** right LATEX_PARAM)
{
    *left  = nullptr;
    *right = nullptr;

    err_t err = _DL(left);
    if (err != DIFF_OK) return err;

    err = _DR(right);
    if (err != DIFF_OK)
    {
        DestroyNode(*left);
        *left = nullptr;
    }

    return err;
}

err_t BuildRightSquare (const node_t* node, node_t** out LATEX_PARAM)
{
    node_t* first  = nullptr;
    node_t* second = nullptr;
    *out = nullptr;

    err_t err = _CR(&first);
    if (err != DIFF_OK) return err;

    err = _CR(&second);
    if (err != DIFF_OK)
    {
        DestroyNode(first);
        return err;
    }

    err = _MULL(first, second, out);

    ON_LATEX (
        LatexAddStep(tex, node, nullptr);
    )

    if (err != DIFF_OK)
    {
        DestroyNode(first);
        DestroyNode(second);
    }

    return err;
}

err_t BuildCrossTerms (const node_t* node, char diff_var, node_t** left_term, node_t** right_term LATEX_PARAM)
{
    node_t* diff_left  = nullptr;
    node_t* diff_right = nullptr;
    node_t* copy_left  = nullptr;
    node_t* copy_right = nullptr;

    *left_term  = nullptr;
    *right_term = nullptr;

    err_t err = DiffChildren(node, diff_var, &diff_left, &diff_right LATEX_ARG(tex));
    if (err != DIFF_OK) return err;

    err = _CL(&copy_left);
    if (err == DIFF_OK) err = _CR(&copy_right);
    if (err == DIFF_OK) err = _MULL(diff_left, copy_right, left_term);
    if (err == DIFF_OK) err = _MULL(copy_left, diff_right, right_term);

    if (err != DIFF_OK)
    {
        if (*left_term != nullptr)
        {
            DestroyNode(*left_term);
            *left_term = nullptr;
        }
        else
        {
            DestroyNode(diff_left);
            DestroyNode(copy_right);
        }
        DestroyNode(copy_left);
        DestroyNode(diff_right);
    }

    return err;
}

err_t DiffMul (const node_t* node, char diff_var, node_t** out LATEX_PARAM)
{
    node_t* left_part  = nullptr;
    node_t* right_part = nullptr;
    *out = nullptr;

    err_t err = BuildCrossTerms(node, diff_var, &left_part, &right_part LATEX_ARG(tex));
    if (err != DIFF_OK) return err;

    err = _ADD(left_part, right_part, out);
    if (err != DIFF_OK)
    {
        DestroyNode(left_part);
        DestroyNode(right_part);
    }

    return err;
}

err_t DiffDiv (const node_t* node, char diff_var, node_t** out LATEX_PARAM)
{
    node_t* left_part_up  = nullptr;
    node_t* right_part_up = nullptr;
    node_t* numerator     = nullptr;
    node_t* denominator   = nullptr;
    *out = nullptr;

    err_t err = BuildCrossTerms(node, diff_var, &left_part_up, &right_part_up LATEX_ARG(tex));
    if (err != DIFF_OK) return err;

    err = _SUB(left_part_up, right_part_up, &numerator);
    if (err != DIFF_OK)
    {
        DestroyNode(left_part_up);
        DestroyNode(right_part_up);
        return err;
    }

    err = BuildRightSquare(node, &denominator ON_LATEX(, tex));
    if (err != DIFF_OK)
    {
        DestroyNode(numerator);
        return err;
    }

    err = _DIV(numerator, denominator, out);
    if (err != DIFF_OK)
    {
        DestroyNode(numerator);
        DestroyNode(denominator);
    }

    return err;
}

err_t DiffSin (const node_t* node, char diff_var, node_t** out LATEX_PARAM)
{
    node_t* arg_copy = nullptr;
    node_t* cos_node = nullptr;
    node_t* d_arg    = nullptr;
    *out = nullptr;

    err_t err = _CR(&arg_copy);
    if (err == DIFF_OK) err = _COS(arg_copy, &cos_node);
    if (err == DIFF_OK) err = _DR(&d_arg);
    if (err == DIFF_OK) err = _MULL(cos_node, d_arg, out);

    if (err != DIFF_OK)
    {
        DestroyNode(cos_node != nullptr ? cos_node : arg_copy);
        DestroyNode(d_arg);
    }

    return err;
}

err_t DiffCos (const node_t* node, char diff_var, node_t** out LATEX_PARAM)
{
    node_t* arg_copy = nullptr;
    node_t* sin_node = nullptr;
    node_t* d_arg    = nullptr;
    node_t* neg_sin  = nullptr;
    node_t* new_num  = nullptr;
    *out = nullptr;

    err_t err = _CR(&arg_copy);
    if (err == DIFF_OK) err = _SIN(arg_copy, &sin_node);
    if (err == DIFF_OK) err = _NUM(-1.0, &new_num);
    if (err == DIFF_OK) err = _MULL(sin_node, new_num, &neg_sin);
    if (err == DIFF_OK) err = _DR(&d_arg);
    if (err == DIFF_OK) err = _MULL(neg_sin, d_arg, out);

    if (err != DIFF_OK)
    {
        if (neg_sin != nullptr)
            DestroyNode(neg_sin);
        else
        {
            DestroyNode(sin_node != nullptr ? sin_node : arg_copy);
            DestroyNode(new_num);
        }
        DestroyNode(d_arg);
    }

    return err;
}

static bool HasVar (const node_t* node, char diff_var)
{
    if (node == nullptr)   return false;
    if (node->type == VAR) return node->value.var == diff_var;

    return HasVar(node->left, diff_var) || HasVar(node->right, diff_var);
}

//NOTE u(x)^c
static err_t DiffPowPower (const node_t* node, char diff_var, node_t** out LATEX_PARAM)
{
    node_t* val_const_1  = nullptr; _CPY(node->right, &val_const_1);
    node_t* val_const_2  = nullptr; _CPY(node->right, &val_const_2);
    node_t* val_func     = nullptr; _CPY(node->left,  &val_func);
    node_t* diff_func    = nullptr; _DIF(node->left,  &diff_func);

    node_t* one = nullptr; _NUM(1.0, &one);
    node_t* sub = nullptr; _SUB(val_const_2, one, &sub);
    node_t* pow = nullptr; _POW(val_func, sub, &pow);
    node_t* mul = nullptr; _MULL(val_const_1, pow, &mul);

    return _MULL(mul, diff_func, out);
}

// NOTE c^v(x) -> c^v * ln(c) * v'
static err_t DiffPowExp (const node_t* node, char diff_var, node_t** out LATEX_PARAM)
{
    node_t* base      = nullptr; _CPY(node, &base);
    node_t* val_const = nullptr; _CPY(node->left, &val_const);
    node_t* diff_func = nullptr; _DIF(node->right, &diff_func);

    node_t* ln_c = nullptr; _LN(val_const, &ln_c);
    node_t* mul  = nullptr; _MULL(base, ln_c, &mul);

    return _MULL(mul, diff_func, out);
}

// u(x)^v(x) -> u^v * (v * ln(u))'
static err_t DiffPowGeneral (const node_t* node, char diff_var, node_t** out LATEX_PARAM)
{
    node_t* base   = nullptr; _CPY(node, &base);
    node_t* foot   = nullptr; _CPY(node->left,  &foot);
    node_t* hight  = nullptr; _CPY(node->right, &hight);

    node_t* ln_u   = nullptr; _LN(foot, &ln_u);
    node_t* v_ln_u = nullptr; _MULL(hight, ln_u, &v_ln_u);

    node_t* diff_prod = nullptr; _DIF(v_ln_u, &diff_prod);
    DestroyNode(v_ln_u);

    return _MULL(base, diff_prod, out);
}

err_t DiffPow (const node_t* node, char diff_var, node_t** out LATEX_PARAM)
{
    assert(node);
    assert(out);

    bool left_var  = HasVar(node->left,  diff_var);
    bool right_var = HasVar(node->right, diff_var);

    if (!left_var && !right_var) return _NUM(0.0, out);
    if ( left_var && !right_var) return DiffPowPower  (node, diff_var, out LATEX_ARG(tex));
    if (!left_var &&  right_var) return DiffPowExp    (node, diff_var, out LATEX_ARG(tex));

    return DiffPowGeneral(node, diff_var, out LATEX_ARG(tex));
}

err_t DiffLn (const node_t* node, char diff_var, node_t** out LATEX_PARAM)
{
    *out = nullptr;

    if (node->right == nullptr)
        return DIFF_ERR_NULL_PTR;

    node_t* arg_copy = nullptr;
    node_t* diff_arg    = nullptr;

    err_t err = _CR(&arg_copy);
    if (err == DIFF_OK) err = _DR(&diff_arg);

    if (err == DIFF_OK)
    {
        err = _DIV(diff_arg, arg_copy, out);
        if (err == DIFF_OK)
        {
            diff_arg    = nullptr;
            arg_copy = nullptr;
        }
    }

    if (err != DIFF_OK)
    {
        DestroyNode(arg_copy);
        DestroyNode(diff_arg);
    }

    return err;
}

err_t DiffOp (const node_t* node, char diff_var, node_t** out LATEX_PARAM)
{
    switch (node->value.op)
    {
        case ADD:  return DiffAdd(node, diff_var, out LATEX_ARG(tex));
        case SUB:  return DiffSub(node, diff_var, out LATEX_ARG(tex));
        case MULL: return DiffMul(node, diff_var, out LATEX_ARG(tex));
        case DIV:  return DiffDiv(node, diff_var, out LATEX_ARG(tex));
        case SIN:  return DiffSin(node, diff_var, out LATEX_ARG(tex));
        case COS:  return DiffCos(node, diff_var, out LATEX_ARG(tex));
        case POW:  return DiffPow(node, diff_var, out LATEX_ARG(tex));
        case LN:   return DiffLn (node, diff_var, out LATEX_ARG(tex));
        default:   return DIFF_ERR_BAD_OP;
    }
}

#undef _DL
#undef _DR
#undef _CL
#undef _CR

err_t DiffN (const node_t* node, char diff_var, int order, node_t** out LATEX_PARAM)
{
    assert(node);
    assert(out);
    *out = nullptr;

    if (order < 0)
        return DIFF_ERR_BAD_OP;

    node_t* cur = nullptr;
    err_t err = CopyNode(node, &cur);
    if (err != DIFF_OK) return err;

    for (size_t i = 0; i < order; i++)
    {
        node_t* next = nullptr;

        err = Diff(cur, diff_var, &next LATEX_ARG(tex));
        DestroyNode(cur);

        if (err != DIFF_OK)
            return err;

        ON_LATEX(
            char raw_header[64] = {};
            snprintf(raw_header, sizeof(raw_header), "Сырая производная порядка %d:", i + 1);
            LatexAddStep(tex, next, raw_header);
        )

        err = Simplify(&next LATEX_ARG(tex));
        if (err != DIFF_OK)
        {
            DestroyNode(next);
            return err;
        }

        ON_LATEX(
            char header[64] = {};
            snprintf(header, sizeof(header), "После упрощения (порядок %d):", i + 1);
            LatexAddStep(tex, next, header);
        )

        cur = next;
    }

    *out = cur;
    return DIFF_OK;
}

bool IsEqual (double a, double b)
{
    return fabs(a - b) < EPSILON;
}

err_t ReplaceNum (node_t** node, double val, bool* status)
{
    node_t* new_node = nullptr;

    err_t err = _NUM(val, &new_node);
    if (err != DIFF_OK)
        return err;

    DestroyNode(*node);
    *node   = new_node;
    *status = true;

    return DIFF_OK;
}

err_t ReplaceChild (node_t** node, node_t* delete_node, node_t* connect_node, bool* status)
{
    DestroyNode(delete_node);
    free(*node);

    *node   = connect_node;
    *status = true;

    return DIFF_OK;
}

bool IsNum (const node_t* node, double val)
{
    return node != nullptr && node->type == NUM && IsEqual(node->value.num, val);
}

err_t Simplify (node_t** node LATEX_PARAM)
{
    assert(node);

    bool status = true;
    while (status)
    {
        bool const_changed = false;
        err_t err = SimplifyConst(node, &const_changed);
        if (err != DIFF_OK)
            return err;

        ON_LATEX(
            if (const_changed)
                LatexAddStep(tex, *node, "После свертки констант:");
        )

        bool base_changed = false;
        err = SimplifyBase(node, &base_changed);
        if (err != DIFF_OK)
            return err;

        ON_LATEX(
            if (base_changed)
                LatexAddStep(tex, *node, "После базовых упрощений:");
        )

        status = const_changed || base_changed;
    }

    return DIFF_OK;
}

err_t SimplifyConst (node_t** node, bool* status)
{
    assert(node);

    if (*node == nullptr || (*node)->type != OP)
        return DIFF_OK;

    err_t err = SimplifyConst(&(*node)->left, status);
    if (err != DIFF_OK) return err;

    err = SimplifyConst(&(*node)->right, status);
    if (err != DIFF_OK) return err;

    node_t* cur = *node;

    if (IsUnaryOp(cur->value.op))
        return SimplifyUnaryConst(node, status);

    if (cur->left->type != NUM || cur->right->type != NUM)
        return DIFF_OK;

    double first_num  = cur->left->value.num;
    double second_num = cur->right->value.num;
    double result     = 0.0;

    switch (cur->value.op)
    {
        case ADD:  result = first_num + second_num; break;
        case SUB:  result = first_num - second_num; break;
        case MULL: result = first_num * second_num; break;
        case DIV:
            if (IsEqual(second_num, 0.0))
                return DIFF_OK;
            result = first_num / second_num;
            break;

        case SIN:
        case COS:
        case POW: 
        default:
            return DIFF_OK;
    }

    return ReplaceNum(node, result, status);
}

err_t SimplifyBase (node_t** node, bool* status)
{
    assert(node);

    if (*node == nullptr || (*node)->type != OP)
        return DIFF_OK;

    err_t err = SimplifyBase(&(*node)->left, status);
    if (err != DIFF_OK)
        return err;

    err = SimplifyBase(&(*node)->right, status);
    if (err != DIFF_OK)
        return err;

    node_t* cur = *node;

    switch (cur->value.op)
    {
        case ADD:
            if (_IS_NUL(cur->left))  return _RCL(node, cur, status);
            if (_IS_NUL(cur->right)) return _RCR(node, cur, status);
            break;

        case SUB:
            if (_IS_NUL(cur->right)) return _RCR(node, cur, status);
            break;

        case MULL:
            if (_IS_NUL(cur->left) || _IS_NUL(cur->right)) return _RN(0.0);
            if (_IS_ONE(cur->left))  return _RCL(node, cur, status);
            if (_IS_ONE(cur->right)) return _RCR(node, cur, status);
            break;

        case DIV:
            if (_IS_NUL(cur->left))  return _RN(0.0);
            if (_IS_ONE(cur->right)) return _RCR(node, cur, status);
            break;

        case SIN: break;
        case COS: break;

        case POW:
            if (_IS_NUL(cur->right)) return _RN(1.0);
            if (_IS_ONE(cur->right)) return _RCR(node, cur, status);
            if (_IS_ONE(cur->left))  return _RN(1.0);
            if (_IS_NUL(cur->left))  return _RN(0.0);
            break;

        case LN: break;

        default:
            break;
    }

    return DIFF_OK;
}

err_t SimplifyUnaryConst (node_t** node, bool* status)
{
    assert(node);
    assert(*node);

    node_t* cur = *node;

    if (cur->right == nullptr || cur->right->type != NUM)
        return DIFF_OK;

    double arg    = cur->right->value.num;
    double result = 0.0;

    if      (cur->value.op == SIN) result = sin(arg);
    else if (cur->value.op == COS) result = cos(arg);
    else if (cur->value.op == LN)  result = log(arg);
    else                           return DIFF_OK;

    return ReplaceNum(node, result, status);
}

err_t SetVar (var_array_t* array, char name, double value)
{
    assert(array);

    for (size_t i = 0; i < MAX_VARS; i++)
    {
        if (array->items[i].name == name)
        {
            array->items[i].value = value;
            return DIFF_OK;
        }
    }

    if (array->count >= MAX_VARS)
        return DIFF_ERR_VAR_OVERFLOW;

    array->items[array->count].value = value;
    array->items[array->count].name  = name;
    array->count++;

    return DIFF_OK;
}

err_t GetVar (var_array_t* array, char name, double* out) //TODO to struct the same param
{
    assert(array);
    assert(out);

    for (size_t i = 0; i < MAX_VARS; i++)
    {
        if (array->items[i].name == name)
        {
            *out = array->items[i].value;
            return DIFF_OK;
        }
    }

    return DIFF_ERR_NO_VAR;
}

err_t SolveTree (node_t* node, var_array_t* array, double* out)
{
    assert(node);
    assert(array);
    assert(out);

    switch (node->type)
    {
        case NUM:
            *out = node->value.num;
            return DIFF_OK;

        case VAR: return GetVar(array, node->value.var, out);
        case OP:  return SolverOp(node, array, out);

        default:
            return DIFF_ERR_BAD_TYPE;
    }
}

err_t SolverOp (node_t* node, var_array_t* array, double* out)
{
    double left  = 0.0;
    double right = 0.0;
    err_t err    = DIFF_OK;

    if (!IsUnaryOp(node->value.op))
    {
        err = SolveTree(node->left, array, &left);
        if (err != DIFF_OK)
            return err;
    }

    err = SolveTree(node->right, array, &right);
    if (err != DIFF_OK)
        return err;

    switch (node->value.op)
    {
        case ADD:  *out = left + right; return DIFF_OK;
        case SUB:  *out = left - right; return DIFF_OK;
        case MULL: *out = left * right; return DIFF_OK;
        case DIV:
            if (IsEqual(right, 0.0))
                return DIFF_ERR_DIV_ZERO;
            *out = left / right;
            return DIFF_OK;

        case SIN:  *out = sin(right);       return DIFF_OK;
        case COS:  *out = cos(right);       return DIFF_OK;
        case POW:  *out = pow(left, right); return DIFF_OK;
        case LN:   *out = log(right);       return DIFF_OK;

        default:
            return DIFF_ERR_BAD_OP;
    }
}

bool IsUnaryOp (cmd_n op)
{
    return (op == SIN || op == COS || op == LN);
}

static node_t* BuildTerm (char diff_var, double point_x0, double coeff, int degree)
{
    node_t* var_node     = nullptr;
    node_t* point_node   = nullptr;
    node_t* shift_node   = nullptr;
    node_t* degree_node  = nullptr;
    node_t* pow_node     = nullptr;
    node_t* coeff_node   = nullptr;
    node_t* term_node    = nullptr;

    _VAR(diff_var, &var_node);
    _NUM(point_x0, &point_node);
    _SUB(var_node, point_node, &shift_node);        

    _NUM(degree, &degree_node);
    _POW(shift_node, degree_node, &pow_node);         

    _NUM(coeff, &coeff_node);
    _MULL(coeff_node, pow_node, &term_node);       

    return term_node;
}

err_t MakeTaylor (const node_t* node, char diff_var, double point_x0, int order, node_t** out)
{
    assert(node);
    assert(out);

    var_array_t vars = {};
    SetVar(&vars, diff_var, point_x0);

    node_t* taylor_tree = nullptr;
    _NUM(0.0, &taylor_tree);

    double factorial = 1.0;

    for (size_t degree = 0; degree <= order; degree++)
    {
        if (degree > 1)
            factorial *= degree;

        node_t* deriv_tree = nullptr;
        DiffN(node, diff_var, degree, &deriv_tree LATEX_ARG(nullptr));

        double deriv_value = 0.0;
        err_t err = SolveTree(deriv_tree, &vars, &deriv_value);
        DestroyNode(deriv_tree);

        if (err != DIFF_OK)
        {
            DestroyNode(taylor_tree);
            return err;
        }

        if (!IsEqual(deriv_value, 0.0))
        {
            double  coeff     = deriv_value / factorial;
            node_t* term_node = BuildTerm(diff_var, point_x0, coeff, degree);
            _ADD(taylor_tree, term_node, &taylor_tree);
        }
    }

    Simplify(&taylor_tree LATEX_ARG(nullptr));

    *out = taylor_tree;
    return DIFF_OK;
}