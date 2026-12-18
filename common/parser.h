#pragma once 

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <strings.h>

#include "differ.h"

const int MAX_LEN_NAME = 256;

void SkipSpaces (const char** string);

err_t GetG   (const char** str, node_t** out);
err_t GetE   (const char** str, node_t** out);
err_t GetT   (const char** str, node_t** out);
err_t GetPow (const char** str, node_t** out);
err_t GetP   (const char** str, node_t** out);

err_t GetN (const char** str, node_t** out);
err_t GetF (const char** str, node_t** out);

err_t SyntaxError (const char** str, node_t** out);