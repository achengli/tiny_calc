/* ********************************************************
 * Copyright (c) 2026 NC-BY Yassin Achengli Benmouais
 * ********************************************************
 * auxiliar token library for C parsers.
 * *******************************************************/
#ifndef TOKEN_H
#define TOKEN_H

typedef union {
    int integer_value;
    float float_value;
} number_t;

typedef enum token_type {
    EOF,
    ATOM,
    OP,
    SYMBOL,
    EXPR,
    FUNC
} token_type;

struct token_t {
    token_type type;
    char *lexema;
    number_t value;
    unsigned col;
    unsigned pos;
};

struct token_container {
    struct token_t **container;
    struct token_t **cur;
};

int token_init (struct token_container *container);
int token_push (struct token_container *container, const struct token_t *tkn);
struct token_t *token_advance (struct token_container *container);
struct token_t *token_match (struct token_container *container, const struct token_t *tkn);
void token_clean (struct token_container *container);

#endif
