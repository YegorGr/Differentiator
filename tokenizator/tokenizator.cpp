#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#include "linker.h"
#include "parser.h"

err_token_t CreateNodeToken (token_t** new_token, token_t* last_token, token_type_t type, 
                            val_t val, size_t pos)
{
    assert(new_token);
    *new_token = nullptr;
    
    token_t* ptr_new_token = (token_t*) calloc(1, sizeof(token_t));
    if  (ptr_new_token == nullptr) return TOKEN_ALLOCATE_ERROR;

    ptr_new_token->type = type;
    ptr_new_token->val  = val;
    ptr_new_token->pos  = pos;   
    ptr_new_token->next = nullptr;

    if (last_token != nullptr) last_token->next = ptr_new_token;

    *new_token = ptr_new_token;

    return TOKEN_IS_OKEY;
}

err_token_t NewTokenNum (token_t** new_token, token_t* last_token, 
                        double num, size_t pos)
{
    assert(new_token);

    val_t value = {};
    value.num = num;

    return CreateNodeToken(new_token, last_token, TOKEN_NUM, value, pos);
}

err_token_t NewTokenVar (token_t** new_token, token_t* last_token, 
                        char name, size_t pos)
{
    assert(new_token);

    val_t value = {};
    value.var = name;

    return CreateNodeToken(new_token, last_token, TOKEN_VAR, value, pos);
}

err_token_t NewTokenOp (token_t** new_token, token_t* last_token, 
                        cmd_n op, size_t pos)
{
    assert(new_token);

    val_t value = {};
    value.op = op;

    return CreateNodeToken(new_token, last_token, TOKEN_VAR, value, pos);
}

err_token_t NewTokenFunc (token_t** new_token, token_t* last, 
                          cmd_n func, size_t pos)
{
    assert(new_token);

    val_t value = {};
    value.op = func;
    return CreateNodeToken(new_token, last, TOKEN_FUNC, value, pos);
}

err_token_t NewTokenEmpty (token_t** new_token, token_t* last, token_type_t type, size_t pos)
{
    assert(new_token);

    val_t value = {};
    return CreateNodeToken(new_token, last, type, value, pos);
}

err_token_t Tokenize (const char* str, token_t** out)
{
    assert(str);
    assert(*str);

    *out = nullptr;

    token_t* head = nullptr;
    token_t* tail = nullptr;
    const char* p = str;
    
    while (*p != '\0' && *p != '$')
    {
        SkipSpaces(&p);
        if (*p == '\0' || *p == '$') break;

        size_t pos = (size_t)(p - str);
        token_t* new_token = nullptr;

       err_token_t err = ReadNextToken(&p, pos, tail, &new_token);
       if (err != TOKEN_IS_OKEY)
        {
            DestroyTokens(head);
            return err;
        }

        //!SECTION MoveTail(&head, &tail, &new_token);
    }

    token_t* end_token = nullptr;
    err_token_t err = _T_EOF(&end_token, tail, (size_t) (p - str));
    if (err != DIFF_OK)
        return err;
}

static void SkipSpaces (const char** p)
{
    assert(p);
    assert(*p);

    while (isspace(**p)) 
        (*p)++;
}