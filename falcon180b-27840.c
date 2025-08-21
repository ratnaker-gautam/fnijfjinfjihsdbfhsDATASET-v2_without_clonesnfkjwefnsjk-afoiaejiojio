//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100
#define MAX_CHARS 1000

typedef struct {
    char ch;
    int x, y;
} CharPos;

CharPos textToAsciiArt(char* text, int width, int height) {
    CharPos result = {'\0', 0, 0};
    int i, j, k, n = strlen(text);

    if (n > MAX_CHARS) {
        printf("Error: Text is too long.\n");
        exit(1);
    }

    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            if (i < n && text[i]!= '\n') {
                result.ch = tolower(text[i]);
                result.x = j;
                result.y = i;
                break;
            }
        }
    }

    return result;
}

void printAsciiArt(CharPos pos, int width, int height) {
    int i, j;

    for (i = pos.y; i < height; i++) {
        for (j = pos.x; j < width; j++) {
            printf(" ");
        }
        printf("\n");
    }

    for (i = 0; i < pos.y; i++) {
        for (j = 0; j < pos.x; j++) {
            printf(" ");
        }
        printf("\n");
    }

    printf("%c", pos.ch);
}

int main() {
    char input[MAX_CHARS];
    CharPos pos;

    printf("Enter your text:\n");
    fgets(input, MAX_CHARS, stdin);

    pos = textToAsciiArt(input, MAX_WIDTH, MAX_HEIGHT);
    printAsciiArt(pos, MAX_WIDTH, MAX_HEIGHT);

    return 0;
}