//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 25
#define CHAR_SET ".,-~:;=!*#@"

typedef struct {
    int x, y;
    char c;
    int color;
} pixel;

void draw(pixel *screen, int width, int height, char *text) {
    int i, j;
    int len = strlen(text);
    int x = (MAX_WIDTH - len) / 2;
    int y = (MAX_HEIGHT - 1) / 2;

    for(i = 0; i < len; i++) {
        char c = toupper(text[i]);
        if(c >= 'A' && c <= 'Z') {
            for(j = 0; j < 6; j++) {
                if(CHAR_SET[j] == c) {
                    screen[y * MAX_WIDTH + x + j].c = c;
                    screen[y * MAX_WIDTH + x + j].color = 1;
                }
            }
        }
        x += 6;
    }

    for(i = 0; i < height; i++) {
        for(j = 0; j < width; j++) {
            if(screen[i * width + j].c!= '\0') {
                printf("%c", screen[i * width + j].c);
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void main() {
    char text[100];
    printf("Enter text: ");
    scanf("%s", text);

    pixel screen[MAX_HEIGHT * MAX_WIDTH];
    memset(screen, 0, sizeof(screen));

    draw(screen, MAX_WIDTH, MAX_HEIGHT, text);
}