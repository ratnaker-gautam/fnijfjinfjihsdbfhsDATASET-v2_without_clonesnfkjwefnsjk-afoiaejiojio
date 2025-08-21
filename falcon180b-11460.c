//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 24
#define CHAR_SET "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+-=[]{}|;:,.<>/?`~"

// Function prototypes
void generate_art(char *text);
void print_art(char *art, int width, int height);
int get_random_color();

int main() {
    char text[100];
    printf("Enter some text: ");
    fgets(text, sizeof(text), stdin);
    generate_art(text);
    return 0;
}

void generate_art(char *text) {
    int width, height;
    srand(time(NULL));
    width = rand() % MAX_WIDTH + 1;
    height = rand() % MAX_HEIGHT + 1;
    char *art = malloc(sizeof(char) * width * height);
    int i, j;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            art[i * width + j] = CHAR_SET[rand() % strlen(CHAR_SET)];
        }
    }
    print_art(art, width, height);
    free(art);
}

void print_art(char *art, int width, int height) {
    int i, j;
    for (i = 0; i < height; i++) {
        for (j = 0; j < width; j++) {
            printf("%c", art[i * width + j]);
        }
        printf("\n");
    }
}

int get_random_color() {
    int r = rand() % 256;
    int g = rand() % 256;
    int b = rand() % 256;
    return (r << 16) | (g << 8) | b;
}