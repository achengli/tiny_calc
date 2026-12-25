/* ********************************************************
 * Copyright (c) 2026 NC-BY Yassin Achengli Benmouais
 * ********************************************************
 * parser for tiny symbolic calculator.
 * *******************************************************/
#include "parser.h"

#include <stdlib.h>
#include <string.h>

static const char *func_list[] = {
    "sin",
    "cos",
    "tan",
    "sqrt",
    "log",
    "exp",
    NULL
};

static char *dup_name (const char *name)
{
    size_t n;
    char *copy;

    if (!name) {
        return NULL;
    }

    n = strlen(name) + 1;
    copy = malloc(n);

    if (!copy) {
        return NULL;
    }

    memcpy(copy, name, n);

    return copy;
}

static struct node_t *node_new (void)
{
    struct node_t *node;

    node = malloc(sizeof(struct node_t));

    if (!node) {
        return NULL;
    }

    *node = (struct node_t){0};

    return node;
}

static int is_func_name (const char *name)
{
    unsigned idx;

    if (!name) {
        return 0;
    }

    for (idx = 0; func_list[idx] != NULL; idx++) {
        if (strcmp(func_list[idx], name) == 0) {
            return 1;
        }
    }

    return 0;
}

static int is_symbol_lexema (struct token_t *tkn, const char *lexema)
{
    if (!tkn || tkn->type != SYMBOL || !tkn->lexema || !lexema) {
        return 0;
    }

    return strcmp(tkn->lexema, lexema) == 0;
}

static int at_end (struct token_container *tkns)
{
    struct token_t *cur;

    if (!tkns || !tkns->cur || !*tkns->cur) {
        return 1;
    }

    cur = *tkns->cur;

    return cur->type == EOF;
}

void node_clean (struct node_t *node)
{
    unsigned idx;

    if (!node) {
        return;
    }

    node_clean(node->left);
    node_clean(node->right);

    if (node->args) {
        for (idx = 0; node->args[idx] != NULL; idx++) {
            node_clean(node->args[idx]);
        }
        free(node->args);
    }

    free(node->name);
    free(node);
}

struct node_t *parse_assign (struct token_container *tkns)
{
    struct token_t *cur;
    struct node_t *node;
    struct node_t *expr;
    char *name;

    if (!tkns || !tkns->cur) {
        return NULL;
    }

    cur = *tkns->cur;

    if (!cur || cur->type != SYMBOL || !cur->lexema) {
        return NULL;
    }

    name = dup_name(cur->lexema);

    if (!name) {
        return NULL;
    }

    token_advance(tkns);
    cur = *tkns->cur;

    if (!cur || cur->type != OP || cur->value.integer_value != ASG) {
        free(name);
        return NULL;
    }

    token_advance(tkns);
    expr = parse_expr(tkns);

    if (!expr) {
        free(name);
        return NULL;
    }

    node = node_new();

    if (!node) {
        free(name);
        node_clean(expr);
        return NULL;
    }

    node->type  = NODE_ASSIGN;
    node->name  = name;
    node->left  = expr;

    return node;
}

struct node_t *parse_eq (struct token_container *tkns)
{
    struct token_t *cur;
    struct node_t *left;
    struct node_t *right;
    struct node_t *node;

    left = parse_expr(tkns);

    if (!left) {
        return NULL;
    }

    cur = *tkns->cur;

    if (!cur || cur->type != OP || cur->value.integer_value != EQ) {
        node_clean(left);
        return NULL;
    }

    token_advance(tkns);
    right = parse_expr(tkns);

    if (!right) {
        node_clean(left);
        return NULL;
    }

    node = node_new();

    if (!node) {
        node_clean(left);
        node_clean(right);
        return NULL;
    }

    node->type  = NODE_EQUATION;
    node->left  = left;
    node->right = right;

    return node;
}

struct node_t *parse_expr (struct token_container *tkns)
{
    struct token_t *cur;
    struct node_t *left;
    struct node_t *right;
    struct node_t *node;
    op_type op;

    left = parse_term(tkns);

    if (!left) {
        return NULL;
    }

    while (tkns->cur && *tkns->cur) {
        cur = *tkns->cur;

        if (cur->type != OP) {
            break;
        }

        if (cur->value.integer_value != SUM && cur->value.integer_value != SUB) {
            break;
        }

        op = (op_type)cur->value.integer_value;
        token_advance(tkns);
        right = parse_term(tkns);

        if (!right) {
            node_clean(left);
            return NULL;
        }

        node = node_new();

        if (!node) {
            node_clean(left);
            node_clean(right);
            return NULL;
        }

        node->type  = NODE_BIN;
        node->op    = op;
        node->left  = left;
        node->right = right;
        left        = node;
    }

    return left;
}

struct node_t *parse_term (struct token_container *tkns)
{
    struct token_t *cur;
    struct node_t *left;
    struct node_t *right;
    struct node_t *node;
    op_type op;

    left = parse_power(tkns);

    if (!left) {
        return NULL;
    }

    while (tkns->cur && *tkns->cur) {
        cur = *tkns->cur;

        if (cur->type != OP) {
            break;
        }

        if (cur->value.integer_value != MUL && cur->value.integer_value != DIV) {
            break;
        }

        op = (op_type)cur->value.integer_value;
        token_advance(tkns);
        right = parse_power(tkns);

        if (!right) {
            node_clean(left);
            return NULL;
        }

        node = node_new();

        if (!node) {
            node_clean(left);
            node_clean(right);
            return NULL;
        }

        node->type  = NODE_BIN;
        node->op    = op;
        node->left  = left;
        node->right = right;
        left        = node;
    }

    return left;
}

struct node_t *parse_power (struct token_container *tkns)
{
    struct token_t *cur;
    struct node_t *left;
    struct node_t *right;
    struct node_t *node;

    left = parse_unary(tkns);

    if (!left) {
        return NULL;
    }

    if (!tkns->cur || !*tkns->cur) {
        return left;
    }

    cur = *tkns->cur;

    if (cur->type != OP || cur->value.integer_value != POW) {
        return left;
    }

    token_advance(tkns);
    right = parse_power(tkns);

    if (!right) {
        node_clean(left);
        return NULL;
    }

    node = node_new();

    if (!node) {
        node_clean(left);
        node_clean(right);
        return NULL;
    }

    node->type  = NODE_BIN;
    node->op    = POW;
    node->left  = left;
    node->right = right;

    return node;
}

struct node_t *parse_unary (struct token_container *tkns)
{
    struct token_t *cur;
    struct node_t *expr;
    struct node_t *node;

    if (!tkns || !tkns->cur) {
        return NULL;
    }

    cur = *tkns->cur;

    if (cur && cur->type == OP && cur->value.integer_value == SUB) {
        token_advance(tkns);
        expr = parse_unary(tkns);

        if (!expr) {
            return NULL;
        }

        node = node_new();

        if (!node) {
            node_clean(expr);
            return NULL;
        }

        node->type  = NODE_UNARY;
        node->op    = SUB;
        node->left  = expr;

        return node;
    }

    return parse_prim(tkns);
}

struct node_t **parse_args (struct token_container *tkns)
{
    struct token_t *cur;
    struct node_t **args;
    struct node_t **grown;
    struct node_t *expr;
    unsigned len;

    args = malloc(sizeof(struct node_t *));

    if (!args) {
        return NULL;
    }

    args[0] = NULL;
    len     = 0;

    if (!tkns || !tkns->cur) {
        free(args);
        return NULL;
    }

    cur = *tkns->cur;

    if (is_symbol_lexema(cur, ")")) {
        return args;
    }

    while (1) {
        expr = parse_expr(tkns);

        if (!expr) {
            for (len = 0; args[len] != NULL; len++) {
                node_clean(args[len]);
            }
            free(args);
            return NULL;
        }

        grown = realloc(args, (len + 2) * sizeof(struct node_t *));

        if (!grown) {
            node_clean(expr);
            for (len = 0; args[len] != NULL; len++) {
                node_clean(args[len]);
            }
            free(args);
            return NULL;
        }

        args            = grown;
        args[len]       = expr;
        args[len + 1]   = NULL;
        len++;

        cur = *tkns->cur;

        if (!is_symbol_lexema(cur, ",")) {
            break;
        }

        token_advance(tkns);
    }

    return args;
}

struct node_t *parse_call (struct token_container *tkns)
{
    struct token_t *cur;
    struct node_t *node;
    struct node_t **args;
    char *name;

    if (!tkns || !tkns->cur) {
        return NULL;
    }

    cur = *tkns->cur;

    if (!cur || cur->type != FUNC || !cur->lexema || !is_func_name(cur->lexema)) {
        return NULL;
    }

    name = dup_name(cur->lexema);

    if (!name) {
        return NULL;
    }

    token_advance(tkns);
    cur = *tkns->cur;

    if (!is_symbol_lexema(cur, "(")) {
        free(name);
        return NULL;
    }

    token_advance(tkns);
    args = parse_args(tkns);

    if (!args) {
        free(name);
        return NULL;
    }

    cur = *tkns->cur;

    if (!is_symbol_lexema(cur, ")")) {
        free(name);
        for (unsigned idx = 0; args[idx] != NULL; idx++) {
            node_clean(args[idx]);
        }
        free(args);
        return NULL;
    }

    token_advance(tkns);
    node = node_new();

    if (!node) {
        free(name);
        for (unsigned idx = 0; args[idx] != NULL; idx++) {
            node_clean(args[idx]);
        }
        free(args);
        return NULL;
    }

    node->type  = NODE_CALL;
    node->name  = name;
    node->args  = args;

    return node;
}

struct node_t *parse_prim (struct token_container *tkns)
{
    struct token_t *cur;
    struct node_t *node;
    struct node_t *expr;

    if (!tkns || !tkns->cur) {
        return NULL;
    }

    cur = *tkns->cur;

    if (!cur) {
        return NULL;
    }

    if (cur->type == ATOM) {
        node = node_new();

        if (!node) {
            return NULL;
        }

        node->type  = NODE_ATOM;

        if (cur->lexema && strchr(cur->lexema, '.')) {
            node->value.float_value = cur->value.float_value;
        } else {
            node->value.float_value = (float)cur->value.integer_value;
        }

        token_advance(tkns);

        return node;
    }

    if (cur->type == SYMBOL && cur->lexema &&
            !is_symbol_lexema(cur, "(") &&
            !is_symbol_lexema(cur, ")") &&
            !is_symbol_lexema(cur, ",")) {
        node = node_new();

        if (!node) {
            return NULL;
        }

        node->type  = NODE_SYMB;
        node->name  = dup_name(cur->lexema);

        if (!node->name) {
            free(node);
            return NULL;
        }

        token_advance(tkns);

        return node;
    }

    if (cur->type == FUNC) {
        return parse_call(tkns);
    }

    if (is_symbol_lexema(cur, "(")) {
        token_advance(tkns);
        expr = parse_expr(tkns);

        if (!expr) {
            return NULL;
        }

        cur = *tkns->cur;

        if (!is_symbol_lexema(cur, ")")) {
            node_clean(expr);
            return NULL;
        }

        token_advance(tkns);

        return expr;
    }

    return NULL;
}

struct node_t *parse_input (struct token_container *tkns)
{
    struct token_t *cur, *next;
    struct token_t **saved;
    struct node_t *left, *node;

    if (!tkns || !tkns->cur) {
        return NULL;
    }

    cur     = *tkns->cur;
    next    = NULL;

    if (!cur) {
        return NULL;
    }

    next    = tkns->cur[1];

    if (cur->type == SYMBOL && next && next->type == OP &&
            next->value.integer_value == ASG) {
        return parse_assign(tkns);
    }

    saved   = tkns->cur;
    node    = parse_eq(tkns);

    if (node) {
        if (at_end(tkns)) {
            return node;
        }

        node_clean(node);
    }

    tkns->cur   = saved;
    left        = parse_expr(tkns);

    if (!left) {
        return NULL;
    }

    return left;
}

struct node_t *parse (struct token_container *tkns)
{
    struct node_t *node;

    node = parse_input(tkns);

    if (!node) {
        return NULL;
    }

    if (!at_end(tkns)) {
        node_clean(node);
        return NULL;
    }

    return node;
}
