//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define ART_WIDTH 50
#define ART_HEIGHT 10
#define CHAR_SET_SIZE 40
#define MAX_INPUT_LEN 100

typedef struct {
    char symbol;
    int weight;
} CharSet;

void initialize_char_set(CharSet char_set[], int set_size) {
    for (int i = 0; i < set_size; ++i) {
        char symbol = 'A' + i;
        CharSet cs = {symbol, i};
        char_set[i] = cs;
    }
}

void process_text(const char* text, CharSet char_set[]) {
    int text_len = strlen(text);
    int text_hash = 0;
    for (int i = 0; i < text_len; ++i) {
        text_hash += char_set[text[i] - 'A'].weight;
    }
    generate_art(text_hash, char_set);
}

void generate_art(int seed, CharSet char_set[]) {
    srand(seed);
    for (int y = 0; y < ART_HEIGHT; ++y) {
        for (int x = 0; x < ART_WIDTH; ++x) {
            int char_index = rand() % CHAR_SET_SIZE;
            putchar(char_set[char_index].symbol);
        }
        putchar('\n');
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage: %s <text>\n", argv[0]);
        return 1;
    }

    CharSet char_set[CHAR_SET_SIZE];
    initialize_char_set(char_set, CHAR_SET_SIZE);

    process_text(argv[1], char_set);

    return 0;
}