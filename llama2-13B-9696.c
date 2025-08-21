//LLAMA2-13B DATASET v1.0 Category: Recursive ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEPTH 10
#define MAX_STRlen 100

void print_tree(char *str, int depth);
void recursive_print(char *str, int depth);

int main() {
    char str[] = "Hello World!";
    int depth = 0;

    print_tree(str, depth);

    return 0;
}

void print_tree(char *str, int depth) {
    if (depth == MAX_DEPTH) {
        printf("Depth limit reached! (%d)\n", depth);
        return;
    }

    if (*str == '\0') {
        return;
    }

    printf("Level %d: %c", depth, *str);

    if (*(str + 1) != '\0') {
        print_tree(str + 1, depth + 1);
    }

    if (depth > 0 && *(str + depth) != '\0') {
        recursive_print(str + depth, depth);
    }

    printf("\n");
}

void recursive_print(char *str, int depth) {
    if (depth == 0) {
        printf("%s\n", str);
        return;
    }

    char *p = str;
    while (*p != '\0') {
        if (*p == ' ' || *p == '\t') {
            p++;
            continue;
        }
        if (depth == MAX_DEPTH) {
            printf("Depth limit reached! (%d)\n", depth);
            return;
        }
        recursive_print(p, depth - 1);
        p++;
    }
}