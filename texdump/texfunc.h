#pragma once

#include "differ.h"

err_t LatexDump            (const node_t* orig, const node_t* diff, int order, const char* filename);
static void PrintLatexNode (const node_t* node, FILE* out);
