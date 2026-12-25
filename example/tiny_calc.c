/* ********************************************************
 * Copyright (c) 2026 NC-BY Yassin Achengli Benmouais
 * ********************************************************
 * tiny_calc REPL and script runner.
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

static int run_line (struct eval_ctx *ctx, const char *line, unsigned lineno, int repl)
{
    struct token_container tkns;
    struct node_t *tree;
    struct node_t *result;

    if (token_init(&tkns) != 0) {
        fprintf(stderr, "token_init failed\n");
        return fucK;
    }

    if (lex(line, &tkns) != oK) {
        if (repl) {
            fprintf(stderr, "lex error\n");
        } else {
            fprintf(stderr, "line %u: lex error\n", lineno);
        }
        token_clean(&tkns);
        return fucK;
    }

    tree = parse(&tkns);

    if (!tree) {
        if (repl) {
            fprintf(stderr, "parse error\n");
        } else {
            fprintf(stderr, "line %u: parse error\n", lineno);
        }
        token_clean(&tkns);
        return fucK;
    }

    result = eval(ctx, tree);

    if (!result) {
        if (repl) {
            fprintf(stderr, "eval error\n");
        } else {
            fprintf(stderr, "line %u: eval error\n", lineno);
        }
        node_clean(tree);
        token_clean(&tkns);
        return fucK;
    }

    node_print(result);
    printf("\n");

    node_clean(result);
    node_clean(tree);
    token_clean(&tkns);

    return oK;
}

static int run_repl (void)
{
    char line[256];
    struct eval_ctx ctx;

    if (eval_ctx_init(&ctx) != oK) {
        fprintf(stderr, "eval_ctx_init failed\n");
        return 1;
    }

    printf("tiny_calc repl\n");
    printf("type quit to exit\n");
    fflush(stdout);

    while (1) {
        printf("> ");
        fflush(stdout);

        if (!fgets(line, sizeof(line), stdin)) {
            printf("\n");
            break;
        }

        trim_line(line);

        if (line[0] == '\0') {
            continue;
        }

        if (strcmp(line, "quit") == 0 || strcmp(line, "exit") == 0) {
            break;
        }

        run_line(&ctx, line, 0, 1);
        fflush(stdout);
        fflush(stderr);
    }

    eval_ctx_clean(&ctx);

    return 0;
}

static int run_script (const char *path)
{
    FILE *fp;
    char line[256];
    struct eval_ctx ctx;
    unsigned lineno;
    int rc;

    fp = fopen(path, "r");

    if (!fp) {
        fprintf(stderr, "cannot open %s\n", path);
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

        if (run_line(&ctx, line, lineno, 0) != oK) {
            rc = 1;
            break;
        }
    }

    eval_ctx_clean(&ctx);
    fclose(fp);

    return rc;
}

int main (int argc, char **argv)
{
    if (argc > 2) {
        fprintf(stderr, "usage: tiny_calc [script]\n");
        return 1;
    }

    if (argc == 2) {
        return run_script(argv[1]);
    }

    return run_repl();
}
