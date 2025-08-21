//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WIDTH 80

typedef struct {
    char *text;
    int width;
    int height;
} Art;

Art create_art(char *text) {
    int len = strlen(text);
    int height = (len + MAX_WIDTH - 1) / MAX_WIDTH;
    int width = (height * MAX_WIDTH - len) / 2;

    Art art = {
       .text = text,
       .width = width,
       .height = height
    };

    return art;
}

void print_art(Art *art) {
    int i, j;
    for (i = 0; i < art->height; i++) {
        int start_pos = (i * MAX_WIDTH) - ((art->width - art->height * MAX_WIDTH) / 2);
        for (j = 0; j < art->width; j++) {
            if (art->text[start_pos + j] == '\n') {
                printf("\n");
            } else {
                printf("%c", art->text[start_pos + j]);
            }
        }
    }
}

int main() {
    char input_text[1000];

    printf("Enter the text to convert to ASCII art:\n");
    fgets(input_text, 1000, stdin);

    Art art = create_art(input_text);
    printf("\n");
    print_art(&art);
    printf("\n");

    return 0;
}