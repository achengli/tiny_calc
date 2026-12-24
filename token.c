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
