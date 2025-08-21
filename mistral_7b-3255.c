//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CHAR 256
#define ART_WIDTH 50
#define ART_HEIGHT 10

const char *symbols = " %:.+*#@!$&";

void generate_ascii_art(char text[], int text_len, int art_width, int art_height) {
    int i, j, k;
    char symbol;
    char art[art_height][art_width + 1];

    memset(art, ' ', sizeof(art));

    for (i = 0; i < text_len; i++) {
        text[i] = tolower(text[i]);
        for (j = 0; j < 8; j++) {
            if (strchr(symbols, text[i]) != NULL) {
                symbol = *(strchr(symbols, text[i]) + j);
                break;
            }
            symbol = ' ';
        }

        for (k = 0; k < art_width; k++) {
            art[text[i] % art_height][k] = symbol;
        }
    }

    for (i = 0; i < art_height; i++) {
        for (j = 0; j < art_width; j++) {
            putchar(art[i][j]);
        }
        putchar('\n');
    }
}

int main(int argc, char *argv[]) {
    char text[1024];
    int text_len;

    if (argc < 2) {
        printf("Usage: %s <text>\n", argv[0]);
        return 1;
    }

    strncpy(text, argv[1], sizeof(text) - 1);
    text_len = strlen(text);

    if (text_len > sizeof(text) - 1) {
        printf("Text too long!\n");
        return 1;
    }

    generate_ascii_art(text, text_len, ART_WIDTH, ART_HEIGHT);

    return 0;
}