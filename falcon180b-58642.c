//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WIDTH 80
#define MAX_TEXT_LENGTH 1000

typedef struct {
    char *text;
    int length;
    int width;
} TextArt;

void generate_art(TextArt *art) {
    int i, j;
    char *text = art->text;
    int length = art->length;
    int width = art->width;

    for (i = 0; i < length; i++) {
        char c = text[i];
        if (isalpha(c)) {
            c = tolower(c);
            switch (c) {
                case 'a':
                case 'e':
                case 'i':
                case 'o':
                case 'u':
                    printf(" %c ", c);
                    break;
                default:
                    printf(" %c ", c);
                    break;
            }
        } else {
            printf(" %c ", c);
        }
    }

    for (i = 0; i < width - length; i++) {
        printf(" ");
    }

    printf("\n");
}

int main() {
    char input[MAX_TEXT_LENGTH];
    TextArt art;

    printf("Enter your text (max %d characters): ", MAX_TEXT_LENGTH - 1);
    fgets(input, MAX_TEXT_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';

    art.text = input;
    art.length = strlen(input);
    art.width = MAX_WIDTH;

    generate_art(&art);

    return 0;
}