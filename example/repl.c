/* ********************************************************
 * Copyright (c) 2026 NC-BY Yassin Achengli Benmouais
 * ********************************************************
 * Language REPL for tiny_calc.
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

int main (void)
{
    char line[256];
    struct token_container tkns;
    struct eval_ctx ctx;
    struct node_t *tree;
    float result;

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

        if (token_init(&tkns) != 0) {
            fprintf(stderr, "token_init failed\n");
            return 1;
        }

        if (lex(line, &tkns) != oK) {
            fprintf(stderr, "lex error\n");
            fflush(stderr);
            token_clean(&tkns);
            continue;
        }

        tree = parse(&tkns);

        if (!tree) {
            fprintf(stderr, "parse error\n");
            fflush(stderr);
            token_clean(&tkns);
            continue;
        }

        if (eval(&ctx, tree, &result) != oK) {
            fprintf(stderr, "eval error\n");
            fflush(stderr);
        } else {
            printf("%g\n", result);
        }

        fflush(stdout);

        node_clean(tree);
        token_clean(&tkns);
    }

    eval_ctx_clean(&ctx);

    return 0;
}
