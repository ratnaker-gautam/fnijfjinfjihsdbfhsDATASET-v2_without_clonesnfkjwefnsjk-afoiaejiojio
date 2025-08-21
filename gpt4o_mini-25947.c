//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STACK_SIZE 100
#define MAX_LINE_LENGTH 1024

typedef struct {
    char *data[MAX_STACK_SIZE];
    int top;
} Stack;

void init_stack(Stack *s) {
    s->top = -1;
}

int is_full(Stack *s) {
    return s->top == MAX_STACK_SIZE - 1;
}

int is_empty(Stack *s) {
    return s->top == -1;
}

void push(Stack *s, const char *value) {
    if (!is_full(s)) {
        s->top++;
        s->data[s->top] = strdup(value);
    }
}

char* pop(Stack *s) {
    if (!is_empty(s)) {
        return s->data[s->top--];
    }
    return NULL;
}

char* peek(Stack *s) {
    if (!is_empty(s)) {
        return s->data[s->top];
    }
    return NULL;
}

void free_stack(Stack *s) {
    while (!is_empty(s)) {
        free(pop(s));
    }
}

void indent_output(FILE *output_file, int indent_level) {
    for (int i = 0; i < indent_level; i++) {
        fprintf(output_file, "    ");
    }
}

int is_self_closing(const char *tag) {
    const char *self_closing_tags[] = {"area", "base", "br", "col", "embed", "hr", "img", "input", "keygen", "link", "meta", "param", "source", "track", "wbr", NULL};
    for (int i = 0; self_closing_tags[i] != NULL; i++) {
        if (strcmp(tag, self_closing_tags[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void beautify_html(FILE *input_file, FILE *output_file) {
    Stack stack;
    init_stack(&stack);
    char line[MAX_LINE_LENGTH];
    int indent_level = 0;
    
    while (fgets(line, sizeof(line), input_file)) {
        char *token = strtok(line, " \n");
        while (token != NULL) {
            if (token[0] == '<') {
                if (token[1] != '/') { // Not a closing tag
                    fprintf(output_file, "\n");
                    indent_output(output_file, indent_level);
                    fprintf(output_file, "%s", token);
                    if (!is_self_closing(token + 1)) { // Not self-closing
                        push(&stack, token + 1);
                        indent_level++;
                    }
                } else { // Closing tag
                    indent_level--;
                    fprintf(output_file, "\n");
                    indent_output(output_file, indent_level);
                    fprintf(output_file, "%s", token);
                    pop(&stack);
                }
            } else {
                fprintf(output_file, " %s", token);
            }
            token = strtok(NULL, " \n");
        }
    }
    fprintf(output_file, "\n");
    free_stack(&stack);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input.html> <output.html>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (!input_file) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (!output_file) {
        perror("Error opening output file");
        fclose(input_file);
        return EXIT_FAILURE;
    }

    beautify_html(input_file, output_file);
    
    fclose(input_file);
    fclose(output_file);
    
    printf("HTML beautification completed successfully.\n");
    return EXIT_SUCCESS;
}