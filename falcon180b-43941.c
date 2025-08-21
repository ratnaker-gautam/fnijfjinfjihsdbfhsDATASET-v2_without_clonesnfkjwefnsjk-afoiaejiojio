//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25
#define CHAR_SET "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789,.?!:;\"'`[]{}()<>@#$%^&*+-="

void print_text(char *text) {
    int i, j;
    for (i = 0; text[i]!= '\0'; i++) {
        if (isalpha(text[i])) {
            for (j = 0; j < strlen(CHAR_SET); j++) {
                if (CHAR_SET[j] == text[i]) {
                    printf("%c", CHAR_SET[j]);
                }
            }
        } else {
            printf("%c", text[i]);
        }
    }
    printf("\n");
}

void print_ascii_art(char *text, int x, int y) {
    int i, j;
    for (i = 0; text[i]!= '\0'; i++) {
        if (isalpha(text[i])) {
            for (j = 0; j < strlen(CHAR_SET); j++) {
                if (CHAR_SET[j] == text[i]) {
                    printf("%c", CHAR_SET[j]);
                }
            }
        } else {
            printf("%c", text[i]);
        }
        if (i % WIDTH == 0) {
            printf("\n");
        }
    }
}

int main() {
    char text[1000];
    printf("Enter text to convert to ASCII art:\n");
    fgets(text, sizeof(text), stdin);
    print_text(text);
    print_ascii_art(text, 0, 0);
    return 0;
}