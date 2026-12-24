/* ********************************************************
 * Copyright (c) 2026 NC-BY Yassin Achengli Benmouais
 * ********************************************************
 * lexer for tiny_C lang.
 * *******************************************************/
#include "lexer.h"
#include "token.h"
#include "string.h"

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
    return (p == '+' || p == '-' || p == '*' || p == '/' || p == '=' || p == ':');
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
        } else if (_is_symbol(*(p + ptx)) && *(p + ptx) == '(' && ptx > 0) {
            return oK;
        } else {
            return fucK;
        }
    }
    return oK;
}

int lex (const char *frm, struct token_container *tkns)
{
    size_t ptr = 0;

    if (!tkns) {
        return fucK;
    }

    if (strlen(frm) == 0) {
        return oK;
    }

    while (ptr < strlen(frm)) {
        if (_is_symbol (frm[ptr])) {
            if (_is_function(&frm[ptr])) {

            } else {
            }
        } else if (_is_whitespace (frm[ptr])) {
        } else if (_is_number (frm[ptr])) { 
        } else if (_is_op (frm[ptr])) {
        } else if (_is_eof (frm[ptr])) {
        }
consume:
        ptr++;
avoid:
        continue;
    }

    return oK;
}
