//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LEN 100
#define NUM_SYMB 26

typedef struct {
    char sym;
    int idx;
} symbol;

symbol table[NUM_SYMB];

void init_table() {
    int i;
    for (i = 0; i < NUM_SYMB; i++) {
        table[i].sym = 'A' + i;
        table[i].idx = i;
    }
}

void decode(char *str, int start, int depth) {
    if (*str == '\0') {
        return;
    }

    int i = 0;
    char c = *str;
    if (depth > 0 && table[depth - 1].sym == c) {
        decode(str + 1, start, depth - 1);
    } else {
        printf("%c", table[start].sym);
        if (depth > 0) {
            decode(str + 1, start, depth);
        }
    }
}

void encode(char *str, int start, int depth) {
    if (*str == '\0') {
        return;
    }

    int i;
    char c = *str;
    if (depth > 0 && table[depth - 1].sym == c) {
        encode(str + 1, start, depth - 1);
    } else {
        table[depth].sym = c;
        table[depth].idx = start;
        encode(str + 1, start + 1, depth + 1);
    }
}

int main() {
    char original[MAX_LEN];
    char encoded[MAX_LEN];

    init_table();

    printf("Enter the original string: ");
    scanf("%s", original);

    int len = strlen(original);
    printf("Enter a symbol to start the encoding sequence: ");
    char start_sym;
    scanf(" %c", &start_sym);

    encode(original, start_sym, 0);

    printf("\nEncoded string: ");
    for (int i = 0; i < len; i++) {
        printf("%c", table[i].sym);
    }

    printf("\nDecoding the encoded string...\n");

    decode(original, table[0].idx, len - 1);
    printf("\n");

    return 0;
}