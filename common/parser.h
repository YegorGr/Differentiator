#pragma once 

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

#include "differ.h"

void SkipSpaces (const char** string);

err_t GetG (const char** str, node_t** out);
err_t GetE (const char** str, node_t** out);
err_t GetT (const char** str, node_t** out);
err_t GetP (const char** str, node_t** out);

err_t GetN (const char** str, node_t** out);
err_t GetV (const char** str, node_t** out);

err_t SyntaxError (const char** str, node_t** out);