#include <stdio.h>
#include <stdlib.h>

typedef struct Ast {
    char op;             /* '+', '-', '*', '/' albo 'n' dla liczby */
    float value;         /* używane tylko, gdy op == 'n' */
    struct Ast *left;
    struct Ast *right;
} Ast;

static const char *p;    /* bieżący znak analizowanego tekstu */

static void skip_spaces(void) {
    while (*p == ' ') {
        p++;
    }
}

static Ast *new_ast(char op, float value, Ast *left, Ast *right) {
    Ast *node = malloc(sizeof *node);
    if (node == NULL) {
        fprintf(stderr, "error: memory allocation failure\n");
        exit(1);
    }
    node->op = op;
    node->value = value;
    node->left = left;
    node->right = right;
    return node;
}

static void print_ast(const Ast *node) {
    if (node->op == 'n') {
        printf("%.4f", node->value);
        return;
    }
    printf("(%c ", node->op);
    print_ast(node->left);
    printf(" ");
    print_ast(node->right);
    printf(")");
}

static void free_ast(Ast *node) {
    if (node == NULL) {
        return;
    }
    free_ast(node->left);
    free_ast(node->right);
    free(node);
}

static Ast *parse_expression(void);

static Ast *parse_factor(void) {
    skip_spaces();
    if (*p == '(') {
        p++;
        Ast *inner = parse_expression();
        skip_spaces();
        p++;                       /* pomiń ')' */
        return inner;
    }
    char *end;
    float v = strtof(p, &end);
    p = end;
    return new_ast('n', v, NULL, NULL);
}

static Ast *parse_term(void) {
    return parse_factor();         /* TODO */
}

static Ast *parse_expression(void) {
    return parse_term();           /* TODO */
}

int main(void) {
    const char *inputs[] = {"7", "(3.5)", "((2))"};
    for (size_t i = 0; i < sizeof inputs / sizeof inputs[0]; i++) {
        p = inputs[i];
        Ast *tree = parse_expression();
        print_ast(tree);
        printf("\n");
        free_ast(tree);
    }
    return 0;
}