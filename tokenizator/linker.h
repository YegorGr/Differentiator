#include <stdio.h>
#include <stdlib.h>

enum err_token_t
{
    TOKEN_IS_OKEY,
    TOKEN_ALLOCATE_ERROR,
};

enum token_type_t 
{
    TOKEN_NUM,
    TOKEN_VAR,
    TOKEN_FUNC,
    TOKEN_BR_RIGHT,
    TOKEN_BR_LEFT,
    TOKEN_EOF,
};

enum cmd_t
{
    ADD,
    SUB,
    MULL,
    DIV,
};

enum fnc_t 
{
    BR_R,
    BR_L,
};

union token_val_t
{
    double num;
    cmd_t  op;
    fnc_t  func;
    char   var;
};

struct token_t 
{
    node_t       
    token_type_t type;
    token_val_t  val;
    size_t       pos;
    token_t*     next;
};