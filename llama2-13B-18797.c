//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1024
#define MAX_DEPTH 5

// Function to print a tree of lines, with each line indented by one level
void print_tree(char **lines, int num_lines, int depth) {
    if (depth == MAX_DEPTH) {
        printf("Depth limit reached\n");
        return;
    }

    // Print the current line
    for (int i = 0; i < strlen(lines[num_lines - 1]); i++) {
        putchar(lines[num_lines - 1][i] == '\n' ? ' ' : lines[num_lines - 1][i]);
    }
    putchar('\n');

    // Recursively print the child lines
    for (int i = 0; i < num_lines; i++) {
        if (lines[i][0] == '(') {
            // Recursively print the child lines
            print_tree(lines, i + 1, depth + 1);
        } else if (lines[i][0] == '(' && lines[i][strcspn(lines[i], ")") - 1] == ')') {
            // This line is a leaf node, print it and then move on
            for (int j = 0; j < strlen(lines[i]); j++) {
                putchar(lines[i][j] == '\n' ? ' ' : lines[i][j]);
            }
            putchar('\n');
        }
    }
}

int main() {
    char *lines[] = {
        "Hello, world!",
        "This is a test.",
        "A very long line that wraps around.",
        "This is another line.",
        "This line has a nested sub-line: (This is a nested line.)",
        "This is the last line."
    };
    int num_lines = sizeof(lines) / sizeof(lines[0]);

    // Print the tree of lines
    print_tree(lines, num_lines, 1);

    return 0;
}