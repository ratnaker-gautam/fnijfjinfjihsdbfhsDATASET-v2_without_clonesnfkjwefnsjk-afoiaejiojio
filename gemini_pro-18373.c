//GEMINI-pro DATASET v1.0 Category: User Input Sanitizer ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_LEN 1024

typedef enum {
    INPUT_TYPE_INT,
    INPUT_TYPE_FLOAT,
    INPUT_TYPE_STRING,
    INPUT_TYPE_UNKNOWN
} input_type_t;

typedef struct {
    input_type_t type;
    union {
        int i;
        float f;
        char *s;
    } value;
} input_value_t;

input_value_t *sanitize_input(const char *input) {
    input_value_t *value = malloc(sizeof(input_value_t));
    if (!value) {
        return NULL;
    }

    // Determine the input type
    if (strchr(input, '.')) {
        value->type = INPUT_TYPE_FLOAT;
        value->value.f = strtof(input, NULL);
    } else if (strchr(input, ',') || strchr(input, ' ')) {
        value->type = INPUT_TYPE_INT;
        value->value.i = strtol(input, NULL, 10);
    } else {
        value->type = INPUT_TYPE_STRING;
        value->value.s = strdup(input);
    }

    return value;
}

void free_input_value(input_value_t *value) {
    if (value->type == INPUT_TYPE_STRING) {
        free(value->value.s);
    }
    free(value);
}

int main() {
    char input[MAX_INPUT_LEN];

    printf("Enter an integer, float, or string: ");
    fgets(input, MAX_INPUT_LEN, stdin);

    input_value_t *value = sanitize_input(input);
    if (!value) {
        printf("Failed to sanitize input\n");
        return EXIT_FAILURE;
    }

    // Print the sanitized input
    switch (value->type) {
        case INPUT_TYPE_INT:
            printf("Integer: %d\n", value->value.i);
            break;
        case INPUT_TYPE_FLOAT:
            printf("Float: %f\n", value->value.f);
            break;
        case INPUT_TYPE_STRING:
            printf("String: %s\n", value->value.s);
            break;
        case INPUT_TYPE_UNKNOWN:
            printf("Unknown input type\n");
            break;
    }

    free_input_value(value);

    return EXIT_SUCCESS;
}