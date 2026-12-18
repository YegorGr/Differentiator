#include <time.h>
#include "texfunc.h"

static void PrintLatexNode (const node_t* node, FILE* out);

static const char* PHRASES[] = {
    "Китайские дети решают такое в уме, но DDX качки долго думают над следующем преобразованием: ",
    "Параллельно делая несколько подхов на руки и ноги можно заметить следующее: ",
    "Для simple людей из DDX очевидно следующее:",
    "Забавно смотреть как качок не может решить эот пример: ",
    "Довольно очевидно для многих обладателей абонемента INFINITY DDX следующее выражение: ",
    "Неуд по дискрану это нормально, главное уметь преобразовывать вот такие очевидные вещи:"
};

static const size_t PHRASES_COUNT = sizeof(PHRASES) / sizeof(PHRASES[0]);

FILE* LatexBegin (const char* filename)
{
    assert(filename);
    srand((unsigned int)time(nullptr));

    FILE* tex = fopen(filename, "w");
    if (tex == nullptr) return nullptr;

    fprintf(tex, "\\documentclass[a4paper,12pt]{article}\n"
                 "\\usepackage[utf8]{inputenc}\n"
                 "\\usepackage[russian]{babel}\n"
                 "\\usepackage{amsmath}\n"
                 "\\usepackage{breqn}\n"
                 "\\begin{document}\n\n");
    return tex;
}

void LatexAddStep (FILE* tex, const node_t* node, const char* custom_text)
{
    if (tex == nullptr || node == nullptr) return;

    const char* text = custom_text ? custom_text : PHRASES[rand() % PHRASES_COUNT];

    fprintf(tex, "%s\n"
                 "\\begin{dmath}\n    ", text);
    PrintLatexNode(node, tex);
    fprintf(tex, "\n\\end{dmath}\n\n");
}

err_t LatexEnd (FILE* tex, const char* filename)
{
    assert(tex);
    assert(filename);

    fprintf(tex, "\\end{document}\n");
    fclose(tex);

    char cmd[MAX_BUFFER] = {};
    snprintf(cmd, sizeof(cmd), "pdflatex -interaction=nonstopmode \"%s\" > NUL 2>&1", filename);
    return (system(cmd) == 0) ? DIFF_OK : DIFF_ERR_SYSTEM;
}

static void PrintLatexNode (const node_t* node, FILE* out)
{
    if (node == nullptr) return;

    if (node->type == NUM)
    {
        if (node->value.num < 0.0)
            fprintf(out, "(%g)", node->value.num);
        else
            fprintf(out, "%g", node->value.num);
        return;
    }

    if (node->type == VAR) { fprintf(out, "%c", node->value.var); return; }

    switch (node->value.op)
    {
        case ADD:
            fprintf(out, "("); PrintLatexNode(node->left, out);
            fprintf(out, " + "); PrintLatexNode(node->right, out); fprintf(out, ")");
            break;

        case SUB:
            fprintf(out, "("); PrintLatexNode(node->left, out);
            fprintf(out, " - "); PrintLatexNode(node->right, out); fprintf(out, ")");
            break;

        case MULL:
            PrintLatexNode(node->left, out);
            fprintf(out, " \\cdot ");
            PrintLatexNode(node->right, out);

            break;
        case DIV:
            fprintf(out, "\\frac{"); PrintLatexNode(node->left, out);
            fprintf(out, "}{");      PrintLatexNode(node->right, out); fprintf(out, "}");
            break;

        case SIN:
            fprintf(out, "\\sin("); PrintLatexNode(node->right, out); fprintf(out, ")");
            break;

        case COS:
            fprintf(out, "\\cos("); PrintLatexNode(node->right, out); fprintf(out, ")");
            break;
        
        case POW:
            fprintf(out, "{");
            if (node->left->type == OP) fprintf(out, "(");
            PrintLatexNode(node->left, out);
            if (node->left->type == OP) fprintf(out, ")");
            fprintf(out, "}^{");
            PrintLatexNode(node->right, out);
            fprintf(out, "}");
            break;

        default: break;
    }
}

void LatexTitlePage (FILE* tex)
{
    if (tex == nullptr) return;

    fprintf(tex,
            "\\begin{titlepage}\n"
            "    \\centering\n"
            "    {\\large МФТИ\\par}\n"
            "    \\vspace{0.3cm}\n"
            "    \\rule{\\linewidth}{0.5mm} \\\\[0.5cm]\n"
            "    {\\Huge \\bfseries Дифференцирование \\par}\n"
            "    \\vspace{0.4cm}\n"
            "    {\\LARGE Программа тренировок $\\dfrac{d}{dx}$ (DDX) \\par}\n"
            "    \\vspace{0.3cm}\n"
            "    \\rule{\\linewidth}{0.5mm} \\\\[1.0cm]\n"
            "    {\\large \\textit{Тариф INFINITY офп мальчики} \\par}\n"
            "    \\vspace{1.0cm}\n");

    fprintf(tex,
            "    \\begin{flushright}\n"
            "        \\large\n"
            "        \\textbf{Выполнил:} Гришин Егор \\\\\n"
            "        \\textbf{Статус:} девушки нет\n"
            "    \\end{flushright}\n"
            "\\end{titlepage}\n\n");
}