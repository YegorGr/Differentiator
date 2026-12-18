#include "parser.h"

err_t GetG(const char** str, node_t** out) //TODO buffer struct position the begin of string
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
        err = GetT(str, &right);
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
    err_t err = GetPow(str, &left);
    if (err != DIFF_OK) return err;

    SkipSpaces(str);

    while (**str == '*' || **str == '/')
    {
        char op = **str;
        (*str)++;

        node_t* right = nullptr;
        err = GetPow(str, &right);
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

err_t GetPow (const char** str, node_t** out)
{
    assert(out);
    assert(str);
    assert(*str);

    SkipSpaces(str);

    node_t* left = nullptr;
    err_t err = GetP(str, &left);
    if (err != DIFF_OK)
        return err;

    if (**str == '^')
    {
        (*str)++;

        node_t* right = nullptr;
        err = GetPow(str, &right);

        _POW(left, right, out);
        
        if (err != DIFF_OK) //NOTE macro DELETE assert 
        {
            DestroyNode(left);
            DestroyNode(right);
        }
        
        return err;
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
    if (isalpha(**str)) return GetF(str, out); 

    return DIFF_ERR_SYNTAX;
}

err_t GetN (const char** str, node_t** out)
{
    assert(str);
    assert(*str);
    assert(out);

    SkipSpaces(str);

    char* end  = nullptr;
    double val = strtod(*str, &end); //NOTE check errors

    if (end == *str) return SyntaxError(str, out);

    *str = end;

    return _NUM(val, out);
}

err_t GetF(const char** str, node_t** out)
{
    assert(str);
    assert(*str);
    assert(out);

    SkipSpaces(str);

    if (!isalpha(**str)) return SyntaxError(str, out);

    char name[MAX_LEN_NAME] = {}; //TODO struct
    size_t len = 0;

    while (isalpha(**str) && len < sizeof(name) - 1)
    {
        name[len] = **str;
        len++;
        (*str)++;
    }
    name[len] = '\0';

    SkipSpaces(str);

    if (**str == '(')
    {
        (*str)++;

        node_t* arg = nullptr;
        err_t err = GetE(str, &arg);
        if (err != DIFF_OK) return err;

        SkipSpaces(str);
        if (**str != ')')
        {
            DestroyNode(arg);
            return SyntaxError(str, out);
        }
        (*str)++; 

        if      (strcasecmp(name, "sin") == 0) err = _SIN(arg, out);
        else if (strcasecmp(name, "cos") == 0) err = _COS(arg, out);
        else if (strcasecmp(name, "ln")  == 0) err = _LN(arg, out);
        else                                   return SyntaxError(str, out);
 
        if (err != DIFF_OK) 
        {
            DestroyNode(arg);
            return err;
        }

        return DIFF_OK;
    }

    if (len == 1)
        return _VAR(name[0], out); //TODO fix const char*

    return SyntaxError(str, out);
}

err_t SyntaxError (const char** str, node_t** out)
{
    DestroyNode(*out);
    *out = nullptr;

    fprintf(stderr, "Syntax error at \"%s\"\n", *str); //TODO struct to errors (NO PRINTF!!) 

    return DIFF_ERR_SYNTAX;
}

void SkipSpaces (const char** string)
{
    assert(string);
    assert(*string);

    while (isspace(**string))
        (*string)++;
}