//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAGIC_NUMBER 42

void print_fractal(int depth);
void print_tree(int depth, char* name);
void print_leaf(int depth, char* name);

int main() {
    int depth = 0;
    char* name = "Saruman";

    print_fractal(depth);

    return 0;
}

void print_fractal(int depth) {
    if (depth == 0) {
        printf("Hello, world!n");
    } else {
        char* temp = malloc(sizeof(char) * (depth + 1));
        for (int i = 0; i < depth; i++) {
            temp[i] = ' ';
        }
        temp[depth] = '\n';
        print_tree(depth, temp);
        free(temp);
    }
}

void print_tree(int depth, char* name) {
    if (depth == 0) {
        printf("%s\n", name);
    } else {
        char* left = malloc(sizeof(char) * (depth + 1));
        char* right = malloc(sizeof(char) * (depth + 1));
        for (int i = 0; i < depth; i++) {
            left[i] = ' ';
            right[i] = ' ';
        }
        left[depth] = '\n';
        right[depth] = '\n';
        print_tree(depth - 1, left);
        print_tree(depth - 1, right);
        free(left);
        free(right);
    }
}

void print_leaf(int depth, char* name) {
    if (depth == 0) {
        printf("%s\n", name);
    } else {
        char* temp = malloc(sizeof(char) * (depth + 1));
        for (int i = 0; i < depth; i++) {
            temp[i] = ' ';
        }
        temp[depth] = '\n';
        print_leaf(depth - 1, temp);
        free(temp);
    }
}