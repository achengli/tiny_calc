/* ********************************************************
 * Copyright (c) 2026 NC-BY Yassin Achengli Benmouais
 * ********************************************************
 * AST evaluator for tiny_calc.
 * *******************************************************/
#include "eval.h"

#include <math.h>
#include <stdlib.h>
#include <string.h>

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

static struct eval_bind *find_bind (struct eval_ctx *ctx, const char *name)
{
    struct eval_bind *bind;

    if (!ctx || !name) {
        return NULL;
    }

    bind = ctx->binds;

    while (bind) {
        if (bind->name && strcmp(bind->name, name) == 0) {
            return bind;
        }
        bind = bind->next;
    }

    return NULL;
}

int eval_ctx_init (struct eval_ctx *ctx)
{
    if (!ctx) {
        return fucK;
    }

    ctx->binds = NULL;

    return oK;
}

void eval_ctx_clean (struct eval_ctx *ctx)
{
    struct eval_bind *bind;
    struct eval_bind *next;

    if (!ctx) {
        return;
    }

    bind = ctx->binds;

    while (bind) {
        next = bind->next;
        free(bind->name);
        free(bind);
        bind = next;
    }

    ctx->binds = NULL;
}

int eval_ctx_set (struct eval_ctx *ctx, const char *name, float value)
{
    struct eval_bind *bind;

    if (!ctx || !name) {
        return fucK;
    }

    bind = find_bind(ctx, name);

    if (bind) {
        bind->value = value;
        return oK;
    }

    bind = malloc(sizeof(struct eval_bind));

    if (!bind) {
        return fucK;
    }

    bind->name  = dup_name(name);

    if (!bind->name) {
        free(bind);
        return fucK;
    }

    bind->value = value;
    bind->next  = ctx->binds;
    ctx->binds  = bind;

    return oK;
}

int eval_ctx_get (struct eval_ctx *ctx, const char *name, float *value)
{
    struct eval_bind *bind;

    if (!ctx || !name || !value) {
        return fucK;
    }

    bind = find_bind(ctx, name);

    if (!bind) {
        return fucK;
    }

    *value = bind->value;

    return oK;
}

int eval_atom (struct eval_ctx *ctx, struct node_t *node, float *result)
{
    (void)ctx;

    if (!node || !result || node->type != NODE_ATOM) {
        return fucK;
    }

    *result = node->value.float_value;

    return oK;
}

int eval_symb (struct eval_ctx *ctx, struct node_t *node, float *result)
{
    if (!node || !result || node->type != NODE_SYMB) {
        return fucK;
    }

    return eval_ctx_get(ctx, node->name, result);
}

int eval_unary (struct eval_ctx *ctx, struct node_t *node, float *result)
{
    float value;

    if (!node || !result || node->type != NODE_UNARY || !node->left) {
        return fucK;
    }

    if (eval(ctx, node->left, &value) != oK) {
        return fucK;
    }

    if (node->op != SUB) {
        return fucK;
    }

    *result = -value;

    return oK;
}

int eval_bin (struct eval_ctx *ctx, struct node_t *node, float *result)
{
    float left;
    float right;

    if (!node || !result || node->type != NODE_BIN || !node->left || !node->right) {
        return fucK;
    }

    if (eval(ctx, node->left, &left) != oK) {
        return fucK;
    }

    if (eval(ctx, node->right, &right) != oK) {
        return fucK;
    }

    switch (node->op) {
    case SUM:
        *result = left + right;
        break;
    case SUB:
        *result = left - right;
        break;
    case MUL:
        *result = left * right;
        break;
    case DIV:
        if (right == 0.0f) {
            return fucK;
        }
        *result = left / right;
        break;
    case POW:
        *result = powf(left, right);
        break;
    default:
        return fucK;
    }

    return oK;
}

int eval_call (struct eval_ctx *ctx, struct node_t *node, float *result)
{
    float arg;

    if (!node || !result || node->type != NODE_CALL || !node->name || !node->args) {
        return fucK;
    }

    if (!node->args[0] || node->args[1]) {
        return fucK;
    }

    if (eval(ctx, node->args[0], &arg) != oK) {
        return fucK;
    }

    if (strcmp(node->name, "sin") == 0) {
        *result = sinf(arg);
    } else if (strcmp(node->name, "cos") == 0) {
        *result = cosf(arg);
    } else if (strcmp(node->name, "tan") == 0) {
        *result = tanf(arg);
    } else if (strcmp(node->name, "sqrt") == 0) {
        if (arg < 0.0f) {
            return fucK;
        }
        *result = sqrtf(arg);
    } else if (strcmp(node->name, "log") == 0) {
        if (arg <= 0.0f) {
            return fucK;
        }
        *result = logf(arg);
    } else if (strcmp(node->name, "exp") == 0) {
        *result = expf(arg);
    } else {
        return fucK;
    }

    return oK;
}

int eval_assign (struct eval_ctx *ctx, struct node_t *node, float *result)
{
    float value;

    if (!node || !result || node->type != NODE_ASSIGN || !node->name || !node->left) {
        return fucK;
    }

    if (eval(ctx, node->left, &value) != oK) {
        return fucK;
    }

    if (eval_ctx_set(ctx, node->name, value) != oK) {
        return fucK;
    }

    *result = value;

    return oK;
}

int eval_equation (struct eval_ctx *ctx, struct node_t *node, float *result)
{
    float left;
    float right;

    if (!node || !result || node->type != NODE_EQUATION || !node->left || !node->right) {
        return fucK;
    }

    if (eval(ctx, node->left, &left) != oK) {
        return fucK;
    }

    if (eval(ctx, node->right, &right) != oK) {
        return fucK;
    }

    *result = (fabsf(left - right) < 1e-6f) ? 1.0f : 0.0f;

    return oK;
}

int eval (struct eval_ctx *ctx, struct node_t *node, float *result)
{
    if (!ctx || !node || !result) {
        return fucK;
    }

    switch (node->type) {
    case NODE_ATOM:
        return eval_atom(ctx, node, result);
    case NODE_SYMB:
        return eval_symb(ctx, node, result);
    case NODE_UNARY:
        return eval_unary(ctx, node, result);
    case NODE_BIN:
        return eval_bin(ctx, node, result);
    case NODE_CALL:
        return eval_call(ctx, node, result);
    case NODE_ASSIGN:
        return eval_assign(ctx, node, result);
    case NODE_EQUATION:
        return eval_equation(ctx, node, result);
    default:
        return fucK;
    }
}
