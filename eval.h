/* ********************************************************
 * Copyright (c) 2026 NC-BY Yassin Achengli Benmouais
 * ********************************************************
 * AST evaluator for tiny_calc.
 * *******************************************************/
#ifndef EVAL_H
#define EVAL_H

#include "parser.h"

struct eval_bind {
    char                *name;
    float               value;
    struct eval_bind    *next;
};

struct eval_ctx {
    struct eval_bind    *binds;
};

int     eval_ctx_init   (struct eval_ctx *ctx);
void    eval_ctx_clean  (struct eval_ctx *ctx);
int     eval_ctx_set    (struct eval_ctx *ctx, const char *name, float value);
int     eval_ctx_get    (struct eval_ctx *ctx, const char *name, float *value);

int     eval            (struct eval_ctx *ctx, struct node_t *node, float *result);
int     eval_atom       (struct eval_ctx *ctx, struct node_t *node, float *result);
int     eval_symb       (struct eval_ctx *ctx, struct node_t *node, float *result);
int     eval_unary      (struct eval_ctx *ctx, struct node_t *node, float *result);
int     eval_bin        (struct eval_ctx *ctx, struct node_t *node, float *result);
int     eval_call       (struct eval_ctx *ctx, struct node_t *node, float *result);
int     eval_assign     (struct eval_ctx *ctx, struct node_t *node, float *result);
int     eval_equation   (struct eval_ctx *ctx, struct node_t *node, float *result);

#endif
