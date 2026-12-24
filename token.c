/* ********************************************************
 * Copyright (c) 2026 NC-BY Yassin Achengli Benmouais
 * ********************************************************
 * auxiliar token library for C parsers.
 * *******************************************************/
#include "token.h"

#include <stdlib.h>
#include <string.h>

static unsigned token_len (struct token_t **container)
{
    unsigned len;

    len = 0;

    while (container[len] != NULL) {
        len++;
    }

    return len;
}

static char *dup_lexema (const char *lexema)
{
    size_t n;
    char *copy;

    if (!lexema) {
        return NULL;
    }

    n = strlen(lexema) + 1;
    copy = malloc(n);

    if (!copy) {
        return NULL;
    }

    memcpy(copy, lexema, n);

    return copy;
}

int token_init (struct token_container *container)
{
    if (!container) {
        return -1;
    }

    container->container = malloc(sizeof(*container->container));

    if (!container->container) {
        return -1;
    }

    container->container[0] = NULL;
    container->cur          = container->container;

    return 0;
}

int token_push (struct token_container *container, const struct token_t *tkn)
{
    unsigned len;
    unsigned offset;
    struct token_t **grown;
    struct token_t *copy;

    if (!container || !container->container || !tkn) {
        return -1;
    }

    len = token_len(container->container);
    offset = (unsigned)(container->cur - container->container);
    grown = realloc(container->container, (len + 2) * sizeof(*container->container));

    if (!grown) {
        return -1;
    }

    copy = malloc(sizeof(struct token_t));

    if (!copy) {
        container->container = grown;
        container->cur       = grown + offset;
        return -1;
    }

    *copy = (struct token_t){
        .type = tkn->type,
        .lexema = dup_lexema(tkn->lexema),
        .value = tkn->value,
        .col = tkn->col,
        .pos = tkn->pos
    };

    grown[len]              = copy;
    grown[len+1]            = NULL;
    container->container    = grown;
    container->cur          = grown + offset;

    return 0;
}

struct token_t *token_advance (struct token_container *container)
{
    struct token_t *tkn;

    if (!container || !container->cur) {
        return NULL;
    }

    if (*container->cur == NULL) {
        return NULL;
    }

    tkn = *container->cur;
    container->cur++;

    return tkn;
}

struct token_t *token_match (struct token_container *container, const struct token_t *tkn)
{
    struct token_t *cur;

    if (!container || !container->cur || !tkn) {
        return NULL;
    }

    cur = *container->cur;

    if (!cur) {
        return NULL;
    }

    if (cur->type != tkn->type) {
        return NULL;
    }

    if (tkn->lexema) {
        if (!cur->lexema || strcmp(cur->lexema, tkn->lexema) != 0) {
            return NULL;
        }
    }

    container->cur++;

    return cur;
}

int token_push_eof (struct token_container *container, unsigned pos, unsigned col)
{
    struct token_t tkn;

    tkn = (struct token_t){
        .type = EOF,
        .lexema = NULL,
        .value.integer_value = 0,
        .col = col,
        .pos = pos
    };

    return token_push(container, &tkn);
}

int token_push_atom (struct token_container *container, const char *lexema, const number_t number, unsigned pos, unsigned col)
{
    struct token_t tkn;

    if (!lexema) {
        return fucK;
    }

    tkn = (struct token_t){
        .type = ATOM,
        .lexema = (char *)lexema,
        .value = number,
        .col = col,
        .pos = pos
    };

    return token_push(container, &tkn);
}

int token_push_op (struct token_container *container, const op_type op, unsigned pos, unsigned col)
{
    static const char *op_lexema[] = {
        "+",
        "-",
        "*",
        "/",
        "^",
        "=",
        ":"
    };
    struct token_t tkn;

    if (op < SUM || op > ASG) {
        return fucK;
    }

    tkn = (struct token_t){
        .type = OP,
        .lexema = (char *)op_lexema[op],
        .value.integer_value = (int)op,
        .col = col,
        .pos = pos
    };

    return token_push(container, &tkn);
}

int token_push_symbol (struct token_container *container, const char *lexeme, unsigned pos, unsigned col)
{
    struct token_t tkn;

    if (!lexeme) {
        return fucK;
    }

    tkn = (struct token_t){
        .type = SYMBOL,
        .lexema = (char *)lexeme,
        .value.integer_value = 0,
        .col = col,
        .pos = pos
    };

    return token_push(container, &tkn);
}

int token_push_expr (struct token_container *container, const char *expr, unsigned pos, unsigned col)
{
    struct token_t tkn;

    if (!expr) {
        return fucK;
    }

    tkn = (struct token_t){
        .type = EXPR,
        .lexema = (char *)expr,
        .value.integer_value = 0,
        .col = col,
        .pos = pos
    };

    return token_push(container, &tkn);
}

int token_push_func (struct token_container *container, const char *func_name, unsigned pos, unsigned col)
{
    struct token_t tkn;

    if (!func_name) {
        return fucK;
    }

    tkn = (struct token_t){
        .type = FUNC,
        .lexema = (char *)func_name,
        .value.integer_value = 0,
        .col = col,
        .pos = pos
    };

    return token_push(container, &tkn);
}


void token_clean (struct token_container *container)
{
    unsigned idx;

    if (!container || !container->container) {
        return;
    }

    for (idx = 0; container->container[idx] != NULL; idx++) {
        free(container->container[idx]->lexema);
        free(container->container[idx]);
    }

    free(container->container);
    container->container    = NULL;
    container->cur          = NULL;
}
