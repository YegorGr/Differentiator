#pragma once

#include "differ.h"


FILE* LatexBegin   (const char* filename);
void  LatexAddStep (FILE* tex, const node_t* node, const char* custom_text);
err_t LatexEnd     (FILE* tex, const char* filename);

void  LatexTitlePage (FILE* tex);