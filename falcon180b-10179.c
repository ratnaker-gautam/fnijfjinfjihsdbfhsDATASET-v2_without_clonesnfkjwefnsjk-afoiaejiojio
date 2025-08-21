//Falcon-180B DATASET v1.0 Category: Pixel Art Generator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define CHAR_SET "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz!@#$%^&*()_+-=[]{}|;:,.<>/?`~"

// Function to print a character with color
void print_char(int x, int y, char c, int fg, int bg) {
    printf("\x1B[38;5;%dm\x1B[48;5;%dm%c\x1B[0m", fg, bg, c);
}

// Function to generate a random color
int random_color() {
    return rand() % 8 + 30;
}

// Function to generate a random string of characters
char* random_string(int len) {
    char* str = malloc(len + 1);
    for (int i = 0; i < len; i++) {
        str[i] = CHAR_SET[rand() % strlen(CHAR_SET)];
    }
    str[len] = '\0';
    return str;
}

// Function to generate random pixel art
void generate_art(int x, int y, int width, int height) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int fg = random_color();
            int bg = random_color();
            char c = random_string(1)[0];
            print_char(x + j, y + i, c, fg, bg);
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        generate_art(0, 0, WIDTH, HEIGHT);
        printf("\n");
    }

    return 0;
}