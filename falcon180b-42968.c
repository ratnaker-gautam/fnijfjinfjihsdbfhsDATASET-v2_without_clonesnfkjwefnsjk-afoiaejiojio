//Falcon-180B DATASET v1.0 Category: Error handling ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

#define MAX_LINE_LENGTH 1024

enum {
    ERR_SUCCESS = 0,
    ERR_INVALID_ARGUMENT,
    ERR_FILE_ERROR,
    ERR_MEMORY_ERROR,
    ERR_FORMAT_ERROR
};

typedef struct {
    char *filename;
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    int linenumber;
} FileContext;

static int file_open(FileContext *ctx, const char *filename) {
    ctx->fp = fopen(filename, "r");
    if (ctx->fp == NULL) {
        ctx->filename = strdup(filename);
        ctx->fp = NULL;
        return ERR_FILE_ERROR;
    }
    ctx->filename = strdup(filename);
    ctx->linenumber = 0;
    return ERR_SUCCESS;
}

static int file_read_line(FileContext *ctx, char *buffer, int maxlen) {
    int len;
    if (fgets(ctx->line, MAX_LINE_LENGTH, ctx->fp) == NULL) {
        if (ferror(ctx->fp)) {
            ctx->linenumber++;
            return ERR_FILE_ERROR;
        } else {
            ctx->linenumber++;
            ctx->fp = NULL;
            return ERR_FORMAT_ERROR;
        }
    }
    len = strlen(ctx->line);
    if (len >= maxlen) {
        return ERR_FORMAT_ERROR;
    }
    strcpy(buffer, ctx->line);
    return ERR_SUCCESS;
}

static int file_close(FileContext *ctx) {
    if (ctx->fp!= NULL) {
        fclose(ctx->fp);
        ctx->fp = NULL;
    }
    free(ctx->filename);
    ctx->filename = NULL;
    ctx->linenumber = 0;
    return ERR_SUCCESS;
}

static int handle_error(int errcode, const char *msg) {
    if (errcode!= ERR_SUCCESS) {
        fprintf(stderr, "Error: %s\n", msg);
        exit(1);
    }
    return ERR_SUCCESS;
}

int main() {
    FileContext ctx;
    char buffer[MAX_LINE_LENGTH];
    int errcode;

    if (file_open(&ctx, "nonexistent_file.txt")!= ERR_SUCCESS) {
        return ERR_FILE_ERROR;
    }

    while ((errcode = file_read_line(&ctx, buffer, MAX_LINE_LENGTH)) == ERR_SUCCESS) {
        printf("%d: %s\n", ctx.linenumber, buffer);
    }

    if (file_close(&ctx)!= ERR_SUCCESS) {
        return ERR_FILE_ERROR;
    }

    return ERR_SUCCESS;
}