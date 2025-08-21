//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <poll.h>
#include <errno.h>

#define MAX_LINE_LENGTH 1024

struct lev_ctx {
    char *str1;
    char *str2;
    int len1;
    int len2;
    int **matrix;
};

static int lev_distance(struct lev_ctx *ctx, int i, int j)
{
    if (i == ctx->len1)
        return ctx->len2 - j;
    if (j == ctx->len2)
        return ctx->len1 - i;

    if (ctx->matrix[i][j] != -1)
        return ctx->matrix[i][j];

    int cost = ctx->str1[i] == ctx->str2[j] ? 0 : 1;
    int min = lev_distance(ctx, i + 1, j) + 1;
    int tmp = lev_distance(ctx, i, j + 1) + 1;
    if (tmp < min)
        min = tmp;
    tmp = lev_distance(ctx, i + 1, j + 1) + cost;
    if (tmp < min)
        min = tmp;

    ctx->matrix[i][j] = min;
    return min;
}

static void lev_fini(struct lev_ctx *ctx)
{
    for (int i = 0; i < ctx->len1; i++)
        free(ctx->matrix[i]);
    free(ctx->matrix);
    free(ctx->str1);
    free(ctx->str2);
    free(ctx);
}

static struct lev_ctx *lev_init(const char *str1, const char *str2)
{
    struct lev_ctx *ctx = calloc(1, sizeof(*ctx));
    if (!ctx)
        return NULL;

    ctx->str1 = strdup(str1);
    ctx->str2 = strdup(str2);
    if (!ctx->str1 || !ctx->str2) {
        lev_fini(ctx);
        return NULL;
    }

    ctx->len1 = strlen(str1);
    ctx->len2 = strlen(str2);

    ctx->matrix = calloc(ctx->len1, sizeof(*ctx->matrix));
    if (!ctx->matrix) {
        lev_fini(ctx);
        return NULL;
    }

    for (int i = 0; i < ctx->len1; i++) {
        ctx->matrix[i] = calloc(ctx->len2, sizeof(*ctx->matrix[i]));
        if (!ctx->matrix[i]) {
            lev_fini(ctx);
            return NULL;
        }
        memset(ctx->matrix[i], -1, ctx->len2 * sizeof(*ctx->matrix[i]));
    }

    return ctx;
}

static int lev_calculate(struct lev_ctx *ctx)
{
    return lev_distance(ctx, 0, 0);
}

static void lev_print_usage(void)
{
    fprintf(stderr, "Usage: lev-async [-h] <string1> <string2>\n");
}

int main(int argc, char **argv)
{
    struct pollfd fds[2];
    int fds_size = 0;

    const char *str1 = NULL;
    const char *str2 = NULL;

    int opt;
    while ((opt = getopt(argc, argv, "h")) != -1) {
        switch (opt) {
        case 'h':
            lev_print_usage();
            return 0;
        default:
            lev_print_usage();
            return 1;
        }
    }

    if (optind + 2 != argc) {
        lev_print_usage();
        return 1;
    }

    str1 = argv[optind];
    str2 = argv[optind + 1];

    struct lev_ctx *ctx = lev_init(str1, str2);
    if (!ctx) {
        perror("lev_init");
        return 1;
    }

    fds[fds_size].fd = STDOUT_FILENO;
    fds[fds_size].events = POLLOUT;
    fds_size++;

    while (1) {
        int ret = poll(fds, fds_size, -1);
        if (ret < 0) {
            if (errno == EINTR)
                continue;
            perror("poll");
            lev_fini(ctx);
            return 1;
        }

        if (fds[0].revents & POLLOUT) {
            int distance = lev_calculate(ctx);
            printf("Levenshtein distance: %d\n", distance);
        }
    }

    lev_fini(ctx);
    return 0;
}