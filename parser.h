/* ********************************************************
 * Copyright (c) 2026 NC-BY Yassin Achengli Benmouais
 * ********************************************************
 * parser for tiny symbolic calculator.
 * *******************************************************/
#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"

typedef enum node_type {
    NODE_ATOM,
    NODE_SYMB,
    NODE_UNARY,
    NODE_BIN,
    NODE_CALL,
    NODE_ASSIGN,
    NODE_EQUATION
} node_type;

struct node_t {
    node_type       type;
    op_type         op;
    number_t        value;
    char            *name;
    struct node_t   *left;
    struct node_t   *right;
    struct node_t   **args;
};
/**
grammar production rules:
---
input   := assign | eq | expr
assign  := symb ':' expr
eq      := expr '=' expr
expr    := term (('+'|'-') term)*
term    := power (('*'|'/') power)*
power   := unary ('^' power)?
unary   := '-'unary|prim
prim    := ATOM
        | SYMB
        | FUNC '(' args ')'
        | '(' expr ')'
args    := expr (','expr)*
        | void
**/
struct node_t *parse        (struct token_container *tkns);
void          node_clean    (struct node_t *node);

struct node_t *parse_input  (struct token_container *tkns);
struct node_t *parse_assign (struct token_container *tkns);
struct node_t *parse_eq     (struct token_container *tkns);
struct node_t *parse_expr   (struct token_container *tkns);
struct node_t *parse_term   (struct token_container *tkns);
struct node_t *parse_power  (struct token_container *tkns);
struct node_t *parse_unary  (struct token_container *tkns);
struct node_t *parse_prim   (struct token_container *tkns);
struct node_t *parse_call   (struct token_container *tkns);
struct node_t **parse_args  (struct token_container *tkns);

#endif
