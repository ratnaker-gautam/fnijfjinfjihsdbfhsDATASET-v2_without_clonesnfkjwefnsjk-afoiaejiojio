//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define WIDTH 50
#define HEIGHT 15

typedef struct {
    int ascii;
    int height;
} character;

character char_set[] = {
    {'A', 7}, {'B', 9}, {'C', 8}, {'D', 10}, {'E', 6}, {'F', 5}, {'G', 7}, {'H', 9}, {'I', 6}, {'J', 12},
    {'K', 8}, {'L', 7}, {'M', 13}, {'N', 7}, {'O', 8}, {'P', 8}, {'Q', 10}, {'R', 8}, {'S', 7}, {'T', 6},
    {'U', 7}, {'V', 6}, {'W', 9}, {'X', 8}, {'Y', 8}, {'Z', 10}, {'a', 6}, {'b', 8}, {'c', 8}, {'d', 7},
    {'e', 6}, {'f', 5}, {'g', 7}, {'h', 9}, {'i', 6}, {'j', 12}, {'k', 8}, {'l', 7}, {'m', 13}, {'n', 7},
    {'o', 8}, {'p', 8}, {'q', 10}, {'r', 8}, {'s', 7}, {'t', 6}, {'u', 7}, {'v', 6}, {'w', 9}, {'x', 8},
    {'y', 8}, {'z', 10}, {' ', 3}
};

void print_ascii_art(character *char_set, char text[], int width, int height) {
    int i, j, k;
    int text_len = strlen(text);

    for (i = 0; i < text_len; i++) {
        for (j = 0; j < char_set_size(); j++) {
            if (char_set[j].ascii == toupper(text[i])) {
                for (k = 0; k < char_set[j].height; k++) {
                    int pos_x = i * WIDTH + j % 26 + k % 2;
                    int pos_y = (int)floor(log2(char_set[j].height) / log2(2) + 1) * 2 + j / 26;

                    if (pos_x >= 0 && pos_x < width && pos_y >= 0 && pos_y < height)
                        putchar('#');
                    else
                        putchar(' ');

                    break;
                }
                break;
            }
        }
    }

    putchar('\n');
}

int char_set_size() {
    return sizeof(char_set) / sizeof(character);
}

int main() {
    char text[100];

    printf("Enter a text: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    print_ascii_art(char_set, text, WIDTH, HEIGHT);

    return 0;
}