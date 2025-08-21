//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define WIDTH 80
#define HEIGHT 25

char input_text[WIDTH * HEIGHT];

void clear_screen() {
    system("clear");
}

void print_text() {
    int i, j;
    for (i = 0; i < HEIGHT; i++) {
        for (j = 0; j < WIDTH; j++) {
            printf("%c", input_text[i * WIDTH + j]);
        }
        printf("\n");
    }
}

int main() {
    FILE *file;
    int ch;
    int i = 0;
    int j = 0;

    clear_screen();

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isprint(ch)) {
            input_text[i * WIDTH + j] = ch;
            j++;
        } else {
            i++;
            j = 0;
        }
        if (i * WIDTH >= HEIGHT * WIDTH) {
            break;
        }
    }

    fclose(file);

    print_text();

    return 0;
}