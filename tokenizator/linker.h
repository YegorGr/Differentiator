#include <stdio.h>
#include <stdlib.h>

#include "differ.h"

enum err_token_t
{
    TOKEN_IS_OKEY,
    TOKEN_ALLOCATE_ERROR,
    TOKEN_SYNTAX_ERROR,
};

enum token_type_t 
{
    TOKEN_NUM,
    TOKEN_VAR,
    TOKEN_FUNC,
    TOKEN_OP,
    TOKEN_BR_RIGHT,
    TOKEN_BR_LEFT,
    TOKEN_EOF,
};

struct token_t 
{
    token_type_t type;
    val_t        val;
    size_t       pos;
    token_t*     next;
};

err_token_t CreateNodeToken (token_t** new_token, token_t* last_token, token_type_t type, val_t val, size_t pos);

err_token_t NewTokenNum     (token_t** new_token, token_t* last_token, double num, size_t pos);
err_token_t NewTokenVar     (token_t** new_token, token_t* last_token, char name, size_t pos);
err_token_t NewTokenOp      (token_t** new_token, token_t* last_token, cmd_n op, size_t pos);
err_token_t NewTokenFunc    (token_t** new_token, token_t* last, cmd_n func, size_t pos);
err_token_t NewTokenEmpty   (token_t** new_token, token_t* last, token_type_t type, size_t pos);

err_token_t Tokenize        (const char** str, token_t** out);
