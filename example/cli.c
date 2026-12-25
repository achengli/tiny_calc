/* ********************************************************
 * Copyright (c) 2026 NC-BY Yassin Achengli Benmouais
 * ********************************************************
 * Command line runner for tiny_calc scripts.
 * *******************************************************/
#include "eval.h"

#include <stdio.h>
#include <string.h>

static void trim_line (char *line)
{
    size_t len;

    len = strlen(line);

    while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
        line[len - 1] = '\0';
        len--;
    }
}

static int run_line (struct eval_ctx *ctx, const char *line, unsigned lineno)
{
    struct token_container tkns;
    struct node_t *tree;
    float result;

    if (token_init(&tkns) != 0) {
        fprintf(stderr, "token_init failed\n");
        return fucK;
    }

    if (lex(line, &tkns) != oK) {
        fprintf(stderr, "line %u: lex error\n", lineno);
        token_clean(&tkns);
        return fucK;
    }

    tree = parse(&tkns);

    if (!tree) {
        fprintf(stderr, "line %u: parse error\n", lineno);
        token_clean(&tkns);
        return fucK;
    }

    if (eval(ctx, tree, &result) != oK) {
        fprintf(stderr, "line %u: eval error\n", lineno);
        node_clean(tree);
        token_clean(&tkns);
        return fucK;
    }

    printf("%g\n", result);

    node_clean(tree);
    token_clean(&tkns);

    return oK;
}

int main (int argc, char **argv)
{
    FILE *fp;
    char line[256];
    struct eval_ctx ctx;
    unsigned lineno;
    int rc;

    if (argc != 2) {
        fprintf(stderr, "usage: tiny_calc_cli <script>\n");
        return 1;
    }

    fp = fopen(argv[1], "r");

    if (!fp) {
        fprintf(stderr, "cannot open %s\n", argv[1]);
        return 1;
    }

    if (eval_ctx_init(&ctx) != oK) {
        fprintf(stderr, "eval_ctx_init failed\n");
        fclose(fp);
        return 1;
    }

    lineno  = 0;
    rc      = 0;

    while (fgets(line, sizeof(line), fp)) {
        lineno++;
        trim_line(line);

        if (line[0] == '\0' || line[0] == '#') {
            continue;
        }

        if (run_line(&ctx, line, lineno) != oK) {
            rc = 1;
            break;
        }
    }

    eval_ctx_clean(&ctx);
    fclose(fp);

    return rc;
}
