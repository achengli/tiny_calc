/* ********************************************************
 * Copyright (c) 2026 NC-BY Yassin Achengli Benmouais
 * ********************************************************
 * AST evaluator for tiny_calc.
 * *******************************************************/
#include "eval.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EVAL_MAX_DEPTH 64

static unsigned eval_depth;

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

static struct node_t *node_atom (float value)
{
    struct node_t *node;

    node = node_new();

    if (!node) {
        return NULL;
    }

    node->type              = NODE_ATOM;
    node->value.float_value = value;

    return node;
}

static int is_atom (struct node_t *node)
{
    return node && node->type == NODE_ATOM;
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

struct node_t *node_clone (struct node_t *node)
{
    struct node_t *copy;
    unsigned len;
    unsigned idx;

    if (!node) {
        return NULL;
    }

    copy = node_new();

    if (!copy) {
        return NULL;
    }

    copy->type  = node->type;
    copy->op    = node->op;
    copy->value = node->value;

    if (node->name) {
        copy->name = dup_name(node->name);

        if (!copy->name) {
            node_clean(copy);
            return NULL;
        }
    }

    copy->left  = node_clone(node->left);
    copy->right = node_clone(node->right);

    if ((node->left && !copy->left) || (node->right && !copy->right)) {
        node_clean(copy);
        return NULL;
    }

    if (node->args) {
        len = 0;

        while (node->args[len] != NULL) {
            len++;
        }

        copy->args = malloc((len + 1) * sizeof(struct node_t *));

        if (!copy->args) {
            node_clean(copy);
            return NULL;
        }

        for (idx = 0; idx < len; idx++) {
            copy->args[idx] = node_clone(node->args[idx]);

            if (!copy->args[idx]) {
                copy->args[idx] = NULL;
                node_clean(copy);
                return NULL;
            }
        }

        copy->args[len] = NULL;
    }

    return copy;
}

static const char *op_text (op_type op)
{
    switch (op) {
    case SUM:
        return "+";
    case SUB:
        return "-";
    case MUL:
        return "*";
    case DIV:
        return "/";
    case POW:
        return "^";
    case EQ:
        return "=";
    case ASG:
        return ":";
    default:
        return "?";
    }
}

void node_print (struct node_t *node)
{
    unsigned idx;

    if (!node) {
        printf("NULL");
        return;
    }

    switch (node->type) {
    case NODE_ATOM:
        printf("%g", node->value.float_value);
        break;
    case NODE_SYMB:
        printf("%s", node->name ? node->name : "?");
        break;
    case NODE_UNARY:
        printf("(%s ", op_text(node->op));
        node_print(node->left);
        printf(")");
        break;
    case NODE_BIN:
        printf("(%s ", op_text(node->op));
        node_print(node->left);
        printf(" ");
        node_print(node->right);
        printf(")");
        break;
    case NODE_CALL:
        printf("%s(", node->name ? node->name : "?");
        if (node->args) {
            for (idx = 0; node->args[idx] != NULL; idx++) {
                if (idx > 0) {
                    printf(", ");
                }
                node_print(node->args[idx]);
            }
        }
        printf(")");
        break;
    case NODE_ASSIGN:
        printf("(%s %s ", op_text(ASG), node->name ? node->name : "?");
        node_print(node->left);
        printf(")");
        break;
    case NODE_EQUATION:
        printf("(%s ", op_text(EQ));
        node_print(node->left);
        printf(" ");
        node_print(node->right);
        printf(")");
        break;
    default:
        printf("?");
        break;
    }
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
        node_clean(bind->value);
        free(bind);
        bind = next;
    }

    ctx->binds = NULL;
}

int eval_ctx_set (struct eval_ctx *ctx, const char *name, struct node_t *value)
{
    struct eval_bind *bind;
    struct node_t *copy;

    if (!ctx || !name || !value) {
        return fucK;
    }

    copy = node_clone(value);

    if (!copy) {
        return fucK;
    }

    bind = find_bind(ctx, name);

    if (bind) {
        node_clean(bind->value);
        bind->value = copy;
        return oK;
    }

    bind = malloc(sizeof(struct eval_bind));

    if (!bind) {
        node_clean(copy);
        return fucK;
    }

    bind->name  = dup_name(name);

    if (!bind->name) {
        free(bind);
        node_clean(copy);
        return fucK;
    }

    bind->value = copy;
    bind->next  = ctx->binds;
    ctx->binds  = bind;

    return oK;
}

struct node_t *eval_ctx_get (struct eval_ctx *ctx, const char *name)
{
    struct eval_bind *bind;

    bind = find_bind(ctx, name);

    if (!bind) {
        return NULL;
    }

    return bind->value;
}

struct node_t *eval_atom (struct eval_ctx *ctx, struct node_t *node)
{
    (void)ctx;

    if (!node || node->type != NODE_ATOM) {
        return NULL;
    }

    return node_clone(node);
}

struct node_t *eval_symb (struct eval_ctx *ctx, struct node_t *node)
{
    struct node_t *stored;

    if (!ctx || !node || node->type != NODE_SYMB || !node->name) {
        return NULL;
    }

    stored = eval_ctx_get(ctx, node->name);

    if (!stored) {
        return node_clone(node);
    }

    return eval(ctx, stored);
}

struct node_t *eval_unary (struct eval_ctx *ctx, struct node_t *node)
{
    struct node_t *value;
    struct node_t *result;

    if (!node || node->type != NODE_UNARY || !node->left || node->op != SUB) {
        return NULL;
    }

    value = eval(ctx, node->left);

    if (!value) {
        return NULL;
    }

    if (is_atom(value)) {
        value->value.float_value = -value->value.float_value;
        return value;
    }

    result = node_new();

    if (!result) {
        node_clean(value);
        return NULL;
    }

    result->type    = NODE_UNARY;
    result->op      = SUB;
    result->left    = value;

    return result;
}

struct node_t *eval_bin (struct eval_ctx *ctx, struct node_t *node)
{
    struct node_t *left;
    struct node_t *right;
    struct node_t *result;
    float a;
    float b;
    float value;

    if (!node || node->type != NODE_BIN || !node->left || !node->right) {
        return NULL;
    }

    left = eval(ctx, node->left);

    if (!left) {
        return NULL;
    }

    right = eval(ctx, node->right);

    if (!right) {
        node_clean(left);
        return NULL;
    }

    if (is_atom(left) && is_atom(right)) {
        a = left->value.float_value;
        b = right->value.float_value;

        switch (node->op) {
        case SUM:
            value = a + b;
            break;
        case SUB:
            value = a - b;
            break;
        case MUL:
            value = a * b;
            break;
        case DIV:
            if (b == 0.0f) {
                node_clean(left);
                node_clean(right);
                return NULL;
            }
            value = a / b;
            break;
        case POW:
            value = powf(a, b);
            break;
        default:
            node_clean(left);
            node_clean(right);
            return NULL;
        }

        node_clean(left);
        node_clean(right);

        return node_atom(value);
    }

    result = node_new();

    if (!result) {
        node_clean(left);
        node_clean(right);
        return NULL;
    }

    result->type    = NODE_BIN;
    result->op      = node->op;
    result->left    = left;
    result->right   = right;

    return result;
}

struct node_t *eval_call (struct eval_ctx *ctx, struct node_t *node)
{
    struct node_t *result;
    struct node_t *arg;
    unsigned len;
    unsigned idx;
    float value;
    float out;

    if (!node || node->type != NODE_CALL || !node->name || !node->args) {
        return NULL;
    }

    len = 0;

    while (node->args[len] != NULL) {
        len++;
    }

    result = node_new();

    if (!result) {
        return NULL;
    }

    result->type    = NODE_CALL;
    result->name    = dup_name(node->name);
    result->args    = malloc((len + 1) * sizeof(struct node_t *));

    if (!result->name || !result->args) {
        node_clean(result);
        return NULL;
    }

    for (idx = 0; idx < len; idx++) {
        result->args[idx] = eval(ctx, node->args[idx]);

        if (!result->args[idx]) {
            result->args[idx] = NULL;
            node_clean(result);
            return NULL;
        }
    }

    result->args[len] = NULL;

    if (len != 1 || !is_atom(result->args[0])) {
        return result;
    }

    arg     = result->args[0];
    value   = arg->value.float_value;

    if (strcmp(node->name, "sin") == 0) {
        out = sinf(value);
    } else if (strcmp(node->name, "cos") == 0) {
        out = cosf(value);
    } else if (strcmp(node->name, "tan") == 0) {
        out = tanf(value);
    } else if (strcmp(node->name, "sqrt") == 0) {
        if (value < 0.0f) {
            node_clean(result);
            return NULL;
        }
        out = sqrtf(value);
    } else if (strcmp(node->name, "log") == 0) {
        if (value <= 0.0f) {
            node_clean(result);
            return NULL;
        }
        out = logf(value);
    } else if (strcmp(node->name, "exp") == 0) {
        out = expf(value);
    } else {
        node_clean(result);
        return NULL;
    }

    node_clean(result);

    return node_atom(out);
}

struct node_t *eval_assign (struct eval_ctx *ctx, struct node_t *node)
{
    struct node_t *stored;
    struct node_t *result;

    if (!ctx || !node || node->type != NODE_ASSIGN || !node->name || !node->left) {
        return NULL;
    }

    stored = node_clone(node->left);

    if (!stored) {
        return NULL;
    }

    if (eval_ctx_set(ctx, node->name, stored) != oK) {
        node_clean(stored);
        return NULL;
    }

    node_clean(stored);
    result = eval(ctx, eval_ctx_get(ctx, node->name));

    return result;
}

struct node_t *eval_equation (struct eval_ctx *ctx, struct node_t *node)
{
    struct node_t *left;
    struct node_t *right;
    float result;

    if (!node || node->type != NODE_EQUATION || !node->left || !node->right) {
        return NULL;
    }

    left = eval(ctx, node->left);

    if (!left) {
        return NULL;
    }

    right = eval(ctx, node->right);

    if (!right) {
        node_clean(left);
        return NULL;
    }

    if (!is_atom(left) || !is_atom(right)) {
        node_clean(left);
        node_clean(right);
        return NULL;
    }

    result = (fabsf(left->value.float_value - right->value.float_value) < 1e-6f) ? 1.0f : 0.0f;
    node_clean(left);
    node_clean(right);

    return node_atom(result);
}

struct node_t *eval (struct eval_ctx *ctx, struct node_t *node)
{
    struct node_t *result;

    if (!ctx || !node) {
        return NULL;
    }

    if (eval_depth >= EVAL_MAX_DEPTH) {
        return NULL;
    }

    eval_depth++;

    switch (node->type) {
    case NODE_ATOM:
        result = eval_atom(ctx, node);
        break;
    case NODE_SYMB:
        result = eval_symb(ctx, node);
        break;
    case NODE_UNARY:
        result = eval_unary(ctx, node);
        break;
    case NODE_BIN:
        result = eval_bin(ctx, node);
        break;
    case NODE_CALL:
        result = eval_call(ctx, node);
        break;
    case NODE_ASSIGN:
        result = eval_assign(ctx, node);
        break;
    case NODE_EQUATION:
        result = eval_equation(ctx, node);
        break;
    default:
        result = NULL;
        break;
    }

    eval_depth--;

    return result;
}
