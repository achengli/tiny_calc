/* ********************************************************
 * Copyright (c) 2026 NC-BY Yassin Achengli Benmouais
 * ********************************************************
 * auxiliar token library for C parsers.
 * *******************************************************/
#ifndef TOKEN_H
#define TOKEN_H

#include "tiny.h"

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

typedef enum op_type {
    SUM,
    SUB,
    MUL,
    DIV,
    POW,
    EQ,
    ASG
} op_type;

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

int token_push_eof (struct token_container *container, unsigned pos, unsigned col);
int token_push_atom (struct token_container *container, const char *lexema, const number_t number, unsigned pos, unsigned col);
int token_push_op (struct token_container *container, const op_type op, unsigned pos, unsigned col);
int token_push_symbol (struct token_container *container, const char *lexeme, unsigned pos, unsigned col);
int token_push_expr (struct token_container *container, const char *expr, unsigned pos, unsigned col);
int token_push_func (struct token_container *container, const char *func_name, unsigned pos, unsigned col);

#endif
