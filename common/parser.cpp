#include "parser.h"

err_t GetG(const char** str, node_t** out)
{
    assert(str);
    assert(*str);
    assert(out);

    err_t err = GetE(str, out);
    if (err != DIFF_OK) return err;

    SkipSpaces(str);

    if (**str != '$')
    {
        DestroyNode(*out);
        *out = nullptr;
        return DIFF_ERR_SYNTAX;
    }

    return DIFF_OK;
}

err_t GetE (const char** str, node_t** out)
{
    assert(str);
    assert(*str);
    assert(out);

    node_t* left = nullptr;
    err_t err = GetT(str, &left);
    if (err != DIFF_OK) return err;

    SkipSpaces(str);

    while (**str == '+' || **str == '-')
    {
        char op = **str;
        (*str)++;

        node_t* right = nullptr;
        err_t err = GetT(str, &right);
        if (err != DIFF_OK) return err;

        node_t* parent = nullptr;
        if (op == '+') _ADD(left, right, &parent);
        else           _SUB(left, right, &parent);

        left = parent;
        SkipSpaces(str);
    }

    *out = left;

    return DIFF_OK;
}

err_t GetT (const char** str, node_t** out)
{
    assert(str);
    assert(*str);
    assert(out);

    node_t* left = nullptr;
    err_t err = GetP(str, &left);
    if (err != DIFF_OK) return err;

    SkipSpaces(str);

    while (**str == '*' || **str == '/')
    {
        char op = **str;
        (*str)++;

        node_t* right = nullptr;
        err = GetP(str, &right);
        if (err != DIFF_OK) return err;

        node_t* parent = nullptr;
        if (op == '*') _MULL(left, right, &parent);
        else           _DIV(left, right, &parent);

        left = parent;
        SkipSpaces(str);
    }
    *out = left;

    return DIFF_OK;
}

err_t GetP (const char** str, node_t** out)
{
    assert(str);
    assert(*str);
    assert(out);

    SkipSpaces(str);

    if (**str == '(')
    {
        (*str)++;

        err_t err = GetE(str, out);
        if (err != DIFF_OK) return err;

        SkipSpaces(str);

        if (**str != ')') return SyntaxError(str, out);
        
        (*str)++;

        return DIFF_OK;
    }

    if (isdigit(**str)) return GetN(str, out);
    if (isalpha(**str)) return GetV(str, out); 

    return DIFF_ERR_SYNTAX;
}

err_t GetN (const char** str, node_t** out)
{
    assert(str);
    assert(*str);
    assert(out);

    SkipSpaces(str);

    char* end  = nullptr;
    double val = strtod(*str, &end);

    if (end == *str) return SyntaxError(str, out);

    *str = end;

    return _NUM(val, out);
}

err_t GetV(const char** str, node_t** out)
{
    assert(str);
    assert(*str);
    assert(out);

    SkipSpaces(str);

    if (!isalpha(**str)) return SyntaxError(str, out);

    char var = **str;
    (*str)++;

    return _VAR(var, out);
}

err_t SyntaxError (const char** str, node_t** out)
{
    DestroyNode(*out);
    *out = nullptr;

    fprintf(stderr, "Syntax error at \"%s\"\n", *str);

    return DIFF_ERR_SYNTAX;
}

void SkipSpaces (const char** string)
{
    assert(string);
    assert(*string);

    while (isspace(**string))
        (*string)++;
}