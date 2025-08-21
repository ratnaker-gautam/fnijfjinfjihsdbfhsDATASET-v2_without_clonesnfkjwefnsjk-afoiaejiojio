//LLAMA2-13B DATASET v1.0 Category: Recursive ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_DEPTH 10
#define MAX_CHAR 100

void draw_tree(int depth, char *word);
void draw_branch(int depth, char *word, char c);
void draw_leaf(int depth, char *word);

int main() {
    char word[MAX_CHAR];
    int depth = 0;

    printf("Enter a word: ");
    fgets(word, MAX_CHAR, stdin);

    draw_tree(depth, word);

    return 0;
}

void draw_tree(int depth, char *word) {
    if (depth == 0) {
        draw_leaf(depth, word);
        return;
    }

    char c = word[depth - 1];
    draw_branch(depth, word, c);

    if (depth < MAX_DEPTH) {
        draw_tree(depth + 1, word);
    }
}

void draw_branch(int depth, char *word, char c) {
    if (depth == 0) {
        draw_leaf(depth, word);
        return;
    }

    char left[MAX_CHAR];
    char right[MAX_CHAR];

    int len = strlen(word);
    int i = depth - 1;

    while (i >= 0 && word[i] == c) {
        left[i] = word[i];
        i--;
    }

    while (i >= 0 && word[i] != c) {
        right[i] = word[i];
        i--;
    }

    draw_branch(depth - 1, left, c);
    draw_branch(depth - 1, right, c);
}

void draw_leaf(int depth, char *word) {
    int len = strlen(word);

    for (int i = 0; i < len; i++) {
        printf("%c", word[i]);
    }

    printf("\n");
}