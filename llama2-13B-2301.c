//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: happy
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_LINE_LENGTH 1024
#define MAX_PROGRAM_LENGTH 1024*1024

typedef struct {
    char *name;
    char *definition;
} token_t;

static void lex(char *src, token_t *tokens) {
    char *ptr = src;
    char *end = ptr + strcspn(ptr, " \t\r\n");
    while (end != ptr) {
        if (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n') {
            end++;
        } else {
            break;
        }
    }
    tokens[0].name = ptr;
    tokens[0].definition = end;
    while (end != ptr) {
        end++;
        if (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n') {
            break;
        }
    }
}

static void parse(token_t *tokens, int num_tokens) {
    int i;
    for (i = 0; i < num_tokens; i++) {
        if (strcmp(tokens[i].name, "if") == 0) {
            if (strcmp(tokens[i+1].definition, "true") == 0) {
                printf("Happy code executed\n");
            } else {
                printf("Happy code skipped\n");
            }
            i++;
        } else if (strcmp(tokens[i].name, "while") == 0) {
            if (strcmp(tokens[i+1].definition, "true") == 0) {
                printf("Happy loop executed\n");
            } else {
                printf("Happy loop skipped\n");
            }
            i++;
        } else if (strcmp(tokens[i].name, "for") == 0) {
            if (strcmp(tokens[i+1].definition, "true") == 0) {
                printf("Happy loop executed\n");
            } else {
                printf("Happy loop skipped\n");
            }
            i++;
        } else if (strcmp(tokens[i].name, "int") == 0) {
            int var = atoi(tokens[i+1].definition);
            printf("Happy variable %d defined\n", var);
            i++;
        } else if (strcmp(tokens[i].name, "float") == 0) {
            float var = atof(tokens[i+1].definition);
            printf("Happy variable %f defined\n", var);
            i++;
        } else if (strcmp(tokens[i].name, "main") == 0) {
            break;
        }
    }
}

int main() {
    char src[] = "if (true) { \
                    int x = 5; \
                    float y = 3.14; \
                    while (true) { \
                        printf(\"Happy loop executed\"); \
                    } \
                    for (int i = 0; i < 10; i++) { \
                        printf(\"Happy variable %d defined\", i); \
                    } \
                } else { \
                    printf(\"Happy code skipped\"); \
                }";
    token_t tokens[MAX_LINE_LENGTH];
    int num_tokens = sizeof(src) / sizeof(src[0]);
    lex(src, tokens);
    parse(tokens, num_tokens);
    return 0;
}