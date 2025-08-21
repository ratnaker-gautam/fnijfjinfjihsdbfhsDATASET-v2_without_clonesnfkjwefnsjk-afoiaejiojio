//GEMINI-pro DATASET v1.0 Category: Levenshtein Distance Calculator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include <stdatomic.h>
#include <assert.h>

#define min(a,b) (((a)<(b))?(a):(b))

struct dist_ctx {
    const char *a, *b;
    size_t a_len, b_len;
    size_t **d;
};

static void dist_ctx_free(struct dist_ctx *ctx)
{
    for (size_t i = 0; i < ctx->a_len + 1; i++)
        free(ctx->d[i]);
    free(ctx->d);
    free(ctx);
}

static struct dist_ctx *dist_ctx_alloc(const char *a, const char *b)
{
    struct dist_ctx *ctx = calloc(1, sizeof(*ctx));
    if (!ctx)
        return NULL;

    ctx->a = a;
    ctx->b = b;
    ctx->a_len = strlen(a);
    ctx->b_len = strlen(b);

    ctx->d = calloc(ctx->a_len + 1, sizeof(*ctx->d));
    if (!ctx->d)
        goto err;

    for (size_t i = 0; i < ctx->a_len + 1; i++) {
        ctx->d[i] = calloc(ctx->b_len + 1, sizeof(**ctx->d));
        if (!ctx->d[i])
            goto err;
    }

    return ctx;

err:
    dist_ctx_free(ctx);
    return NULL;
}

static size_t dist(struct dist_ctx *ctx)
{
    for (size_t i = 1; i <= ctx->a_len; i++) {
        ctx->d[i][0] = i;
    }

    for (size_t j = 0; j <= ctx->b_len; j++) {
        ctx->d[0][j] = j;
    }

    for (size_t j = 1; j <= ctx->b_len; j++) {
        for (size_t i = 1; i <= ctx->a_len; i++) {
            size_t del = ctx->d[i - 1][j] + 1;
            size_t ins = ctx->d[i][j - 1] + 1;
            size_t sub = ctx->d[i - 1][j - 1] + (ctx->a[i - 1] != ctx->b[j - 1]);
            ctx->d[i][j] = min(min(del, ins), sub);
        }
    }

    return ctx->d[ctx->a_len][ctx->b_len];
}

int main(void)
{
    const char *a = "kitten";
    const char *b = "sitting";
    struct dist_ctx *ctx = dist_ctx_alloc(a, b);
    if (!ctx)
        return EXIT_FAILURE;

    size_t d = dist(ctx);
    printf("Distance between \"%s\" and \"%s\": %zu\n", a, b, d);

    dist_ctx_free(ctx);
    return EXIT_SUCCESS;
}