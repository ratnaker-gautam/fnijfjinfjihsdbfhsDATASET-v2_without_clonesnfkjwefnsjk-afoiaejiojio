//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: Cyberpunk
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define WIDTH 40
#define HEIGHT 10
#define FONT_SIZE 5
#define BORDER 1

typedef struct {
    char symbol;
    char art[HEIGHT][WIDTH];
} ASCII_FONT;

ASCII_FONT font[] = {
    {'A', {
        {'#', '#', '#', '#', '#'},
        {'#', '#', '#', '#', '#'},
        {'#', '#', 'A', '#', '#'},
        {'#', '#', '#', '#', '#'},
        {'#', '#', '#', '#', '#'}
    }},
    {'B', {
        {'#', '#', '#', '#', '#'},
        {'#', '#', '#', '#', '#'},
        {'#', '#', '#', 'B', '#'},
        {'#', '#', '#', '#', '#'},
        {'#', '#', '#', '#', '#'}
    }},
    // Add more symbols and their corresponding ASCII art here
};

void print_ascii_art(ASCII_FONT *font, char c) {
    if (isalpha(c)) {
        int index = c - 'A';
        if (index >= 0 && index < sizeof(font) / sizeof(ASCII_FONT)) {
            for (int i = 0; i < HEIGHT; i++) {
                for (int j = 0; j < WIDTH; j++) {
                    putchar(font[index].art[i][j]);
                }
                putchar('\n');
            }
        } else {
            putchar(c);
        }
    } else {
        putchar(c);
    }
}

int main() {
    char input[100];

    printf("Enter some text to convert into ASCII art (max 100 characters):\n");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    printf("\nYour text in Cyberpunk ASCII art:\n");

    for (int i = 0; i < strlen(input); i++) {
        print_ascii_art(font, input[i]);
    }

    return 0;
}