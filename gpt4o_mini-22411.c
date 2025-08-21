//GPT-4o-mini DATASET v1.0 Category: HTML beautifier ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_STACK_SIZE 100

// Structure for stack to maintain indent level
typedef struct {
    char *elements[MAX_STACK_SIZE];
    int top;
} Stack;

// Function declarations
void push(Stack *s, const char *tag);
const char *pop(Stack *s);
void beautify_html(FILE *infile, FILE *outfile);

// Main function
int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <input.html> <output.html>\n", argv[0]);
        return 1;
    }

    FILE *infile = fopen(argv[1], "r");
    if (!infile) {
        perror("Error opening input file");
        return 1;
    }

    FILE *outfile = fopen(argv[2], "w");
    if (!outfile) {
        perror("Error opening output file");
        fclose(infile);
        return 1;
    }

    beautify_html(infile, outfile);

    fclose(infile);
    fclose(outfile);
    return 0;
}

// Stack functions
void push(Stack *s, const char *tag) {
    if (s->top < MAX_STACK_SIZE - 1) {
        s->elements[++(s->top)] = strdup(tag);
    }
}

const char *pop(Stack *s) {
    if (s->top >= 0) {
        return s->elements[(s->top)--];
    }
    return NULL;
}

// Function to beautify the HTML
void beautify_html(FILE *infile, FILE *outfile) {
    char line[MAX_LINE_LENGTH];
    Stack stack = {.top = -1};
    int indent_level = 0;

    while (fgets(line, sizeof(line), infile)) {
        char *ptr = line;
        while (*ptr) {
            // Check for opening tag
            if (*ptr == '<' && *(ptr + 1) != '/') {
                // Extract tag name
                char tag[MAX_LINE_LENGTH];
                int len = 0;
                while (*ptr != '>' && *ptr != '\0') {
                    tag[len++] = *ptr++;
                }
                tag[len] = '\0';

                // Indent and print opening tag
                fprintf(outfile, "%*s%s>\n", indent_level * 4, "", tag);
                push(&stack, tag);
                indent_level++;
            }
            // Check for closing tag
            else if (*ptr == '<' && *(ptr + 1) == '/') {
                // Extract tag name
                char tag[MAX_LINE_LENGTH];
                int len = 0;
                while (*ptr != '>' && *ptr != '\0') {
                    tag[len++] = *ptr++;
                }
                tag[len] = '\0';

                // Reduce indent before printing closing tag
                indent_level--;
                fprintf(outfile, "%*s</%s>\n", indent_level * 4, "", tag);
                pop(&stack);
            }
            ptr++;
        }
    }
}