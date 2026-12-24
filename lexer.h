/* ********************************************************
 * Copyright (c) 2026 NC-BY Yassin Achengli Benmouais
 * ********************************************************
 * lexer for tiny_C lang.
 * *******************************************************/
#ifndef LEXER_H
#define LEXER_H

#include "tiny.h"
#include "token.h"

int lex (const char *frm, struct token_container *tkns);

#endif
