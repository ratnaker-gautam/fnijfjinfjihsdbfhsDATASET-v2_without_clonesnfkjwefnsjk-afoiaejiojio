//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 30
#define HEIGHT 10

typedef struct {
    char symbol;
    int x, y;
} Point;

void print_char(char c, int x, int y) {
    int i, j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (i == 1 && j == 1)
                putchar(c);
            else {
                if (x + i < 0 || x + i >= WIDTH || y + j < 0 || y + j >= HEIGHT)
                    putchar(' ');
                else {
                    getchar(); // skip color code
                    putchar(getchar());
                }
            }
        }
        putchar('\n');
    }
}

void print_point(Point *point) {
    int i;

    switch (point->symbol) {
        case 'S':
            print_char('O', point->x, point->y);
            putchar('/');
            print_char('|', point->x, point->y + 1);
            putchar('-');
            print_char('|', point->x, point->y + 2);
            putchar('\\');
            print_char('O', point->x, point->y + 3);
            break;
        case 'E':
            print_char('*', point->x, point->y);
            print_char('*', point->x + 1, point->y);
            print_char('*', point->x + 2, point->y);
            print_char('*', point->x, point->y + 1);
            print_char('*', point->x + 1, point->y + 1);
            print_char('*', point->x + 2, point->y + 1);
            print_char('*', point->x, point->y + 2);
            print_char('*', point->x + 1, point->y + 2);
            print_char('*', point->x + 2, point->y + 2);
            break;
        case ' ':
            putchar(' ');
            break;
        default:
            print_char(point->symbol, point->x, point->y);
            break;
    }
}

void generate_ascii_art(const char *text) {
    int length = strlen(text);
    Point points[length];
    int index = 0;

    for (int i = 0; i < length; i++) {
        switch (text[i]) {
            case 'S':
                points[index].symbol = 'S';
                points[index].x = i % WIDTH;
                points[index].y = i / WIDTH;
                index++;
                break;
            case 'E':
                points[index].symbol = 'E';
                points[index].x = i % WIDTH;
                points[index].y = i / WIDTH;
                index++;
                break;
            default:
                break;
        }
    }

    for (int i = 0; i < index; i++)
        print_point(&points[i]);
}

int main() {
    char text[] = "Steve Eats Elephants";

    printf("\033[1;1H"); // Move cursor to home position

    generate_ascii_art(text);

    return 0;
}