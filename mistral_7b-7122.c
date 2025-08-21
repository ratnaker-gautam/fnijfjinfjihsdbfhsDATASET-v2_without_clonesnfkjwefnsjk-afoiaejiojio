//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 50
#define HEIGHT 10

char art[HEIGHT][WIDTH];

void draw_line(int x, int y, char c) {
    for (int i = 0; i < WIDTH; i++) {
        art[y][i] = (i == x) ? c : art[y][i];
    }
}

void draw_smile(int x, int y) {
    draw_line(x - 2, y, ' ');
    draw_line(x - 1, y, ' ');
    draw_line(x, y, 'O');
    draw_line(x + 1, y, ' ');
    draw_line(x + 2, y, ' ');

    draw_line(x - 2, y + 1, ' ');
    draw_line(x - 1, y + 1, ' ');
    draw_line(x, y + 1, '^');
    draw_line(x + 1, y + 1, ' ');
    draw_line(x + 2, y + 1, ' ');
}

int main() {
    char text[100];
    int len;

    printf("Enter your text: ");
    fgets(text, sizeof(text), stdin);
    len = strlen(text);

    memset(art, ' ', sizeof(art));

    for (int i = 0; i < len; i++) {
        switch (text[i]) {
            case 'a':
                draw_smile(WIDTH / 2, HEIGHT - 2);
                break;
            case 'e':
                for (int j = 0; j < 2; j++) {
                    for (int k = 0; k < WIDTH; k++) {
                        art[HEIGHT - j - 1][k] = '*';
                    }
                }
                break;
            case 'i':
                for (int j = 0; j < 2; j++) {
                    for (int k = WIDTH - 1; k >= 0; k--) {
                        art[HEIGHT - j - 1][k] = '*';
                    }
                }
                break;
            case 'o':
                for (int j = 0; j < 2; j++) {
                    for (int k = 0; k < WIDTH / 2; k++) {
                        art[HEIGHT - j - 1][k] = '*';
                    }
                }
                break;
            case 'u':
                for (int j = 0; j < 2; j++) {
                    for (int k = WIDTH / 2; k < WIDTH; k++) {
                        art[HEIGHT - j - 1][k] = '*';
                    }
                }
                break;
            default:
                break;
        }
    }

    printf("\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(art[i][j]);
        }
        putchar('\n');
    }

    return 0;
}