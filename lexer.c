/* ********************************************************
 * Copyright (c) 2026 NC-BY Yassin Achengli Benmouais
 * ********************************************************
 * lexer for tiny_C lang.
 * *******************************************************/
#include "lexer.h"
#include "token.h"

#include <stdlib.h>
#include <string.h>

static inline int _is_number (const char p)
{
    return (p >= '0' && p <= '9');
}

static inline int _is_symbol (const char p)
{
    return ((p >= 'a' && p <= 'z') || (p >= 'A' && p <= 'Z') ||\
            (p == '_'));
}

static inline int _is_whitespace (const char p)
{
    return (p == ' ' || p == '\t');
}

static inline int _is_eof (const char p)
{
    return (p == '\n' || p == '\r');
}

static inline int _is_op (const char p)
{
    return (p == '+' || p == '-' || p == '*' || p == '/' || p == '^' || p == '=' || p == ':');
}

static int _is_function (const char *p)
{
    size_t ptx = 0;

    if (strlen(p) == 0) {
        return fucK;
    }

    while (ptx < strlen(p)) {
        if (_is_symbol(*(p + ptx)) && *(p + ptx) != '(') {
            ptx++;
            continue;
        } else if (*(p + ptx) == ')') {
            return fucK;
        } else if (_is_number(*(p + ptx)) && ptx > 0) {
            ptx++;
            continue;
        } else if (*(p + ptx) == '(' && ptx > 0) {
            return oK;
        } else {
            return fucK;
        }
    }

    return fucK;
}

static int _func_bounds (const char *p)
{
    size_t ptx = 0;

    while (ptx < strlen(p)) {
        if (*(p + ptx) == '(') {
            return ptx;
        }
        ptx++;
    }

    return fucK;
}

static char *_slice (const char *frm, size_t start, size_t end)
{
    size_t len;
    char *copy;

    len = end - start;
    copy = malloc(len + 1);

    if (!copy) {
        return NULL;
    }

    memcpy(copy, frm + start, len);
    copy[len] = '\0';

    return copy;
}

static int _push_number (const char *frm, size_t *ptr, struct token_container *tkns)
{
    size_t start;
    char *lexema;
    number_t number;
    int rc;

    start = *ptr;

    while (_is_number(frm[*ptr])) {
        (*ptr)++;
    }

    if (frm[*ptr] == '.' && _is_number(frm[*ptr + 1])) {
        (*ptr)++;

        while (_is_number(frm[*ptr])) {
            (*ptr)++;
        }
    }

    lexema = _slice(frm, start, *ptr);

    if (!lexema) {
        return fucK;
    }

    if (strchr(lexema, '.')) {
        number.float_value = strtof(lexema, NULL);
    } else {
        number.integer_value = (int)strtol(lexema, NULL, 10);
    }

    rc = token_push_atom(tkns, lexema, number, (unsigned)start, (unsigned)start + 1);
    free(lexema);

    return rc;
}

static int _push_name (const char *frm, size_t *ptr, struct token_container *tkns)
{
    size_t start;
    char *lexema;
    int rc;

    start = *ptr;

    while (_is_symbol(frm[*ptr]) || (*ptr > start && _is_number(frm[*ptr]))) {
        (*ptr)++;
    }

    lexema = _slice(frm, start, *ptr);

    if (!lexema) {
        return fucK;
    }

    if (_is_function(&frm[start]) == oK) {
        rc = token_push_func(tkns, lexema, (unsigned)start, (unsigned)start + 1);
    } else {
        rc = token_push_symbol(tkns, lexema, (unsigned)start, (unsigned)start + 1);
    }

    free(lexema);

    return rc;
}

static int _push_op (const char op_char, size_t pos, struct token_container *tkns)
{
    op_type op;

    if (op_char == '+') {
        op = SUM;
    } else if (op_char == '-') {
        op = SUB;
    } else if (op_char == '*') {
        op = MUL;
    } else if (op_char == '/') {
        op = DIV;
    } else if (op_char == '^') {
        op = POW;
    } else if (op_char == '=') {
        op = EQ;
    } else if (op_char == ':') {
        op = ASG;
    } else {
        return fucK;
    }

    return token_push_op(tkns, op, (unsigned)pos, (unsigned)pos + 1);
}

int lex (const char *frm, struct token_container *tkns)
{
    size_t ptr = 0;
    int end;
    char paren[2];

    if (!frm || !tkns || !tkns->container) {
        return fucK;
    }

    while (frm[ptr] != '\0') {
        if (_is_whitespace(frm[ptr])) {
            ptr++;
            continue;
        }

        if (_is_eof(frm[ptr])) {
            break;
        }

        if (_is_symbol(frm[ptr])) {
            if (_is_function(&frm[ptr]) == oK) {
                end = _func_bounds(&frm[ptr]);

                if (end == fucK || _push_name(frm, &ptr, tkns) != oK) {
                    return fucK;
                }

                continue;
            }

            if (_push_name(frm, &ptr, tkns) != oK) {
                return fucK;
            }

            continue;
        }

        if (_is_number(frm[ptr])) {
            if (_push_number(frm, &ptr, tkns) != oK) {
                return fucK;
            }

            continue;
        }

        if (_is_op(frm[ptr])) {
            if (_push_op(frm[ptr], ptr, tkns) != oK) {
                return fucK;
            }

            ptr++;
            continue;
        }

        if (frm[ptr] == '(' || frm[ptr] == ')' || frm[ptr] == ',') {
            paren[0] = frm[ptr];
            paren[1] = '\0';

            if (token_push_symbol(tkns, paren, (unsigned)ptr, (unsigned)ptr + 1) != oK) {
                return fucK;
            }

            ptr++;
            continue;
        }

        return fucK;
    }

    return token_push_eof(tkns, (unsigned)ptr, (unsigned)ptr + 1);
}
