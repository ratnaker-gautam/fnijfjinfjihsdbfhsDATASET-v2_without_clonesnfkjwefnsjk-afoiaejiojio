//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STRING_LENGTH 1024
#define MAX_DEPTH 5

void printPeaceful(const char* str, int depth);
void printNewLine(int depth);

int main() {
    srand(time(NULL));
    char str[MAX_STRING_LENGTH];
    int depth = 0;

    printf("Welcome to the peaceful printing program\n");

    while (1) {
        // Generate a random string
        snprintf(str, MAX_STRING_LENGTH, "Hello, world! %d", rand() % 100);

        // Print the string in a peaceful style
        printPeaceful(str, depth);

        // Increase the depth by 1
        depth++;

        // Print a new line after every 5 depths
        if (depth % MAX_DEPTH == 0) {
            printNewLine(depth);
        }
    }

    return 0;
}

void printPeaceful(const char* str, int depth) {
    // Print the string with a peaceful spacing
    for (int i = 0; i < depth; i++) {
        putchar(' ');
    }
    printf("%s\n", str);

    // Print a new line after every 5 depths
    if (depth % MAX_DEPTH == 0) {
        printNewLine(depth);
    }
}

void printNewLine(int depth) {
    // Print a new line with a peaceful spacing
    for (int i = 0; i < depth; i++) {
        putchar(' ');
    }
    putchar('\n');
}