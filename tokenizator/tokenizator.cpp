#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#include "linker.h"

err_token_t CreateNodeToken (token_t** new_token, token_t* last_token, token_type_t type, val_t val)
{
    assert(new_token);
    
    token_t* ptr_new_token = (token_t*) calloc(1, sizeof(token_t));
    if  (ptr_new_token == nullptr) return TOKEN_ALLOCATE_ERROR;

    ptr_new_token->type = type;
    ptr_new_token->val  = val;
    last_token->next    = ptr_new_token;

    *new_token = ptr_new_token;

    return TOKEN_IS_OKEY;
}

err_token_t NewNodeFunc (token_t** new_token, token_t* last_token, token_type_t type, fnc_t val)
{
    assert(new_token);

    token_val_t value = {};

    value.func = val;

    err_token_t err = CreateNodeToken(new_token, last_token, type, value);
    if (err != TOKEN_IS_OKEY) return err;

    return TOKEN_IS_OKEY;
}

int Tokenize (const char** str, token_t** out)
{
    assert(str);
    assert(*str);

    const char** p = str;
    
    while (**p != '\0' && **p != '$')
    {
        SkipSpaces(p);

        size_t pos = (p - str);

        if (**p == '(')
        {   
            token_t* new_token = nullptr;
            NewNodeFunc(&new_token, nullptr, TOKEN_BR_LEFT, BR_L);
            (*p)++;

            continue;
        }

        if (**p == ')')
        {
            token_t* new_token = nullptr;
            NewNodeFunc(&new_token, nullptr, TOKEN_BR_LEFT, BR_R);
            (*p)++;

            continue;   
        }


    }
}

void SkipSpaces (const char** p)
{
    assert(p);
    assert(*p);

    while (isspace(**p)) 
        (*p)++;
}