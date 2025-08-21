//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_CHAR 128
#define ART_WIDTH 40
#define ART_HEIGHT 5

void text_to_ascii(char text[], char ascii[][ART_WIDTH], int *len) {
    int i, j, text_len = strlen(text), ascii_index = 0;
    char symbol;

    for (i = 0; i < ART_HEIGHT; i++) {
        for (j = 0; j < ART_WIDTH; j++) {
            if (j == 0) {
                symbol = text[0] >= 'A' && text[0] <= 'Z' ? text[0] + 32 : text[0];
                ascii[i][j] = symbol > ' ' && symbol < '~' ? symbol : ' ';
            } else {
                if (text_len > i) {
                    symbol = text[i] >= 'A' && text[i] <= 'Z' ? text[i] + 32 : text[i];
                    ascii[i][j] = symbol > ' ' && symbol < '~' ? symbol : ' ';
                } else {
                    ascii[i][j] = ascii[i][j - 1];
                }
            }

            if (ascii[i][j] != ' ') {
                len++;
            }
        }
    }
}

void print_ascii_art(char ascii[][ART_WIDTH], int len) {
    int i, j;

    for (i = 0; i < ART_HEIGHT; i++) {
        for (j = 0; j < ART_WIDTH; j++) {
            printf("%c", ascii[i][j]);
        }
        printf("\n");
    }
}

int main() {
    char text[MAX_CHAR], ascii[ART_HEIGHT][ART_WIDTH];
    int len;

    printf("Enter text: ");
    fgets(text, MAX_CHAR, stdin);

    text_to_ascii(text, ascii, &len);

    printf("\nGenerated ASCII Art:\n");
    print_ascii_art(ascii, len);

    return 0;
}