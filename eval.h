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
    struct node_t       *value;
    struct eval_bind    *next;
};

struct eval_ctx {
    struct eval_bind    *binds;
};

int             eval_ctx_init   (struct eval_ctx *ctx);
void            eval_ctx_clean  (struct eval_ctx *ctx);
int             eval_ctx_set    (struct eval_ctx *ctx, const char *name, struct node_t *value);
struct node_t   *eval_ctx_get   (struct eval_ctx *ctx, const char *name);

struct node_t   *node_clone     (struct node_t *node);
void            node_print      (struct node_t *node);

struct node_t   *eval           (struct eval_ctx *ctx, struct node_t *node);
struct node_t   *eval_atom      (struct eval_ctx *ctx, struct node_t *node);
struct node_t   *eval_symb      (struct eval_ctx *ctx, struct node_t *node);
struct node_t   *eval_unary     (struct eval_ctx *ctx, struct node_t *node);
struct node_t   *eval_bin       (struct eval_ctx *ctx, struct node_t *node);
struct node_t   *eval_call      (struct eval_ctx *ctx, struct node_t *node);
struct node_t   *eval_assign    (struct eval_ctx *ctx, struct node_t *node);
struct node_t   *eval_equation  (struct eval_ctx *ctx, struct node_t *node);

#endif
