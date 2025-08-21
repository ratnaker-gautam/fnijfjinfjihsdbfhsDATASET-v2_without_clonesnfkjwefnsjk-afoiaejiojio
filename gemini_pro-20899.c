//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 1024
#define MAX_SAFE_INPUT_SIZE 100

enum input_type {
    INT,
    FLOAT,
    STRING,
    BOOL
};

struct input_spec {
    enum input_type type;
    int min_value;
    int max_value;
    int min_length;
    int max_length;
};

struct input_context {
    char *input;
    int input_length;
    struct input_spec spec;
};

void enforce_spec(struct input_context *ctx) {
    switch (ctx->spec.type) {
        case INT:
            int val = atoi(ctx->input);
            if (val < ctx->spec.min_value || val > ctx->spec.max_value) {
                fprintf(stderr, "Error: Input '%s' is not within the specified range (%d-%d)\n", ctx->input, ctx->spec.min_value, ctx->spec.max_value);
                exit(1);
            }
            break;

        case FLOAT:
            float fval = atof(ctx->input);
            if (fval < ctx->spec.min_value || fval > ctx->spec.max_value) {
                fprintf(stderr, "Error: Input '%s' is not within the specified range (%f-%f)\n", ctx->input, ctx->spec.min_value, ctx->spec.max_value);
                exit(1);
            }
            break;

        case STRING:
            if (strlen(ctx->input) < ctx->spec.min_length || strlen(ctx->input) > ctx->spec.max_length) {
                fprintf(stderr, "Error: Input '%s' is not within the specified length range (%d-%d)\n", ctx->input, ctx->spec.min_length, ctx->spec.max_length);
                exit(1);
            }
            break;

        case BOOL:
            if (strcmp(ctx->input, "true") != 0 && strcmp(ctx->input, "false") != 0) {
                fprintf(stderr, "Error: Input '%s' is not a valid boolean value (true/false)\n", ctx->input);
                exit(1);
            }
            break;
    }
}

void sanitize_input(struct input_context *ctx) {
    // Trim leading and trailing whitespace
    while (isspace((unsigned char)*ctx->input)) {
        ctx->input++;
        ctx->input_length--;
    }
    while (isspace((unsigned char)ctx->input[ctx->input_length - 1])) {
        ctx->input_length--;
    }

    // Enforce the specified input constraints
    enforce_spec(ctx);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input>\n", argv[0]);
        exit(1);
    }

    char input_buffer[MAX_INPUT_SIZE];
    strcpy(input_buffer, argv[1]);

    struct input_context ctx = {
        .input = input_buffer,
        .input_length = strlen(input_buffer),
        .spec = {
            .type = INT,
            .min_value = 0,
            .max_value = 100,
            .min_length = 1,
            .max_length = 3
        }
    };

    sanitize_input(&ctx);

    // Use the sanitized input here...
    printf("Sanitized input: %s\n", ctx.input);

    return 0;
}