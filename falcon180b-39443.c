//Falcon-180B DATASET v1.0 Category: File handling ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

typedef struct {
    char *filename;
    FILE *fp;
    char buffer[MAX_LINE_LENGTH];
    int line_number;
} FileContext;

void init_file_context(FileContext *ctx, const char *filename) {
    ctx->filename = strdup(filename);
    ctx->fp = fopen(filename, "r");
    if (ctx->fp == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }
    ctx->line_number = 0;
}

void destroy_file_context(FileContext *ctx) {
    fclose(ctx->fp);
    free(ctx->filename);
    free(ctx);
}

char *read_line(FileContext *ctx) {
    char *result = NULL;
    ctx->line_number++;
    if (fgets(ctx->buffer, MAX_LINE_LENGTH, ctx->fp) == NULL) {
        result = strdup("");
    } else {
        result = strdup(ctx->buffer);
        result[strcspn(result, "\n")] = '\0';
    }
    return result;
}

int main() {
    FileContext ctx;
    char *line;
    init_file_context(&ctx, "example.txt");
    while ((line = read_line(&ctx))!= NULL) {
        printf("Line %d: %s\n", ctx.line_number, line);
        free(line);
    }
    destroy_file_context(&ctx);
    return 0;
}