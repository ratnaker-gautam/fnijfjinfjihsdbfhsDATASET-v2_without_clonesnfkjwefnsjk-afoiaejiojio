//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 25
#define CHAR_SET "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789,.?!:;\"'()[]{}<>+-*/=@#$%^&*_~"

char *get_random_string(int len) {
    char *str = malloc(len + 1);
    for (int i = 0; i < len; i++) {
        str[i] = CHAR_SET[rand() % strlen(CHAR_SET)];
    }
    str[len] = '\0';
    return str;
}

void print_ascii_art(char *ascii_art) {
    int len = strlen(ascii_art);
    for (int i = 0; i < MAX_WIDTH; i++) {
        if (i < len) {
            printf("%c", ascii_art[i]);
        } else {
            printf(" ");
        }
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int width = MAX_WIDTH;
    int height = MAX_HEIGHT;
    char *ascii_art = malloc(width * height + 1);
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            ascii_art[i * width + j] = get_random_string(rand() % 10 + 1)[0];
        }
    }
    printf("ASCII ART:\n");
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%c", ascii_art[i * width + j]);
        }
        printf("\n");
    }
    return 0;
}