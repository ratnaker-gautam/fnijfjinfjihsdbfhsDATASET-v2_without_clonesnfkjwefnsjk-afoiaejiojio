//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: Alan Turing
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define TABLE_SIZE 256

typedef struct {
    char c;
    int count;
} char_count;

char_count table[TABLE_SIZE];

void initialize() {
    int i;
    for (i = 0; i < TABLE_SIZE; i++) {
        table[i].c = (char)i;
        table[i].count = 0;
    }
}

void encode_letter(char letter) {
    table[(int)tolower(letter)].count++;
}

void decode_letter(char letter) {
    putchar(table[(int)tolower(letter)].c);
    printf(" %d", table[(int)tolower(letter)].count);
}

void process_word(char *word) {
    int length = strlen(word);
    for (int i = 0; i < length; i++) {
        encode_letter(word[i]);
    }
}

int main() {
    char input[100];
    int state = 0;

    initialize();

    printf("Enter a string: ");
    fgets(input, sizeof(input), stdin);

    // Remove newline character from fgets input
    if (input[strlen(input) - 1] == '\n') {
        input[strlen(input) - 1] = '\0';
    }

    process_word(input);

    printf("\nCharacter frequencies:\n");
    for (int i = 0; i < TABLE_SIZE; i++) {
        if (table[i].count > 0) {
            decode_letter(table[i].c);
            printf(" %s: %d\n", table[i].c, table[i].count);
        }
    }

    return 0;
}