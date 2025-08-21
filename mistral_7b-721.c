//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CHAR 128
#define ART_WIDTH 32
#define ART_HEIGHT 12

typedef struct {
    char symbol;
    int x, y;
} Pattern;

Pattern patterns[] = {
    {'A', 1, 1}, {'B', 2, 1}, {'C', 3, 1}, {'D', 3, 2}, {'E', 3, 3},
    {'F', 2, 2}, {'G', 3, 4}, {'H', 1, 2}, {'I', 1, 3}, {'J', 1, 4},
    {'K', 2, 3}, {'L', 1, 4}, {'M', 2, 4}, {'N', 1, 5}, {'O', 1, 6},
    {'P', 2, 5}, {'Q', 3, 5}, {'R', 2, 6}, {'S', 3, 4}, {'T', 1, 7},
    {'U', 1, 8}, {'V', 2, 5}, {'W', 3, 5}, {'X', 2, 6}, {'Y', 2, 7},
    {'Z', 3, 6}, {' ', 0, 0}
};

void print_pattern(Pattern p) {
    for (int i = 0; i < ART_WIDTH; i++) {
        for (int j = 0; j < ART_HEIGHT; j++) {
            if (p.x + i >= 0 && p.x + i < ART_WIDTH && p.y + j >= 0 && p.y + j < ART_HEIGHT)
                putchar('#');
            else
                putchar(' ');
        }
        putchar('\n');
    }
}

void text_to_art(char *text) {
    for (int i = 0; text[i]; i++) {
        for (int j = 0; patterns[j].symbol; j++) {
            if (text[i] == patterns[j].symbol) {
                print_pattern(patterns[j]);
                break;
            }
        }
    }
}

int main() {
    char text[MAX_CHAR];
    printf("Enter text: ");
    fgets(text, MAX_CHAR, stdin);
    text[strcspn(text, "\n")] = '\0';
    text_to_art(text);
    return 0;
}