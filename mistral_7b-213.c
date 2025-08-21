//MISTRAL-7B DATASET v1.0 Category: HTML beautifier ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX_LINE_LENGTH 1024

typedef struct {
    int isOpen;
    char tag[32];
} TagStack;

void pushTag(TagStack *stack, char *tag) {
    strcpy(stack->tag, tag);
    stack->isOpen = 1;
}

void popTag(TagStack *stack) {
    if (stack->isOpen) {
        printf("<%s>", stack->tag);
        stack->isOpen = 0;
    }
}

int main(int argc, char *argv[]) {
    int i, j;
    char line[MAX_LINE_LENGTH];
    char *token;
    TagStack tagStack[128];
    int top = 0;

    if (argc != 2) {
        printf("Usage: %s <input.html>\n", argv[0]);
        return 1;
    }

    FILE *inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, inputFile)) {
        token = strtok(line, "<>");
        while (token != NULL) {
            for (i = 0; i < strlen(token); i++) {
                if (token[i] == '/') {
                    if (token[i + 1] && (token[i + 1] == '*' || isalpha(token[i + 1]))) {
                        // handle self-closing tags
                        for (j = top; j >= 0; j--) {
                            if (strcmp(tagStack[j].tag, token) == 0) {
                                popTag(&tagStack[j]);
                                break;
                            }
                        }
                        if (j < 0) {
                            fprintf(stderr, "Invalid tag: %s\n", token);
                            return 1;
                        }
                        if (strcmp(token + 1, "script") == 0) {
                            // handle scripts separately
                            printf("<script>\n%s\n</script>", token + 2);
                            continue;
                        }
                        break;
                    }
                }
                if (token[i] == '<') {
                    if (token[i + 1] && token[i + 1] != '/') {
                        pushTag(&tagStack[top++], token);
                    }
                }
                printf("%c", token[i]);
            }
            token = strtok(NULL, "<>");
        }
    }

    fclose(inputFile);

    // print remaining open tags
    for (i = top - 1; i >= 0; i--) {
        printf("<%s>", tagStack[i].tag);
    }

    return 0;
}