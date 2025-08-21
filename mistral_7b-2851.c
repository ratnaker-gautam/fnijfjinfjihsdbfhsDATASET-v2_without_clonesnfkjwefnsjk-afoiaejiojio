//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 10
#define FONT_SIZE 5

typedef struct {
    int x;
    int y;
    char symbol;
} point_t;

void print_string(char *str, int x, int y, int font_size) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        putchar(x + i * font_size);
        putchar(y);
        putchar(str[i]);
        usleep(20000); // Delay between characters for better visibility
    }
}

void print_point(point_t p, int font_size) {
    putchar(p.x);
    putchar(p.y);
    putchar(p.symbol);
}

void clear_screen() {
    printf("\033[2J"); // ANSI escape sequence to clear the terminal screen
}

void draw_rectangle(int x, int y, int width, int height, char symbol) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            point_t p = {x + j, y + i, symbol};
            print_point(p, FONT_SIZE);
        }
        putchar('\n');
    }
}

void draw_text(char *text, int x, int y, int font_size) {
    clear_screen();
    int len = strlen(text);
    for (int i = 0; i < len; i++) {
        int ascii = text[i];
        if (ascii >= 32 && ascii <= 126) { // Printable characters only
            point_t p = {x + i * font_size, y, ascii};
            print_point(p, font_size);
        }
    }
    print_string(text, x, y, font_size);
}

int main(int argc, char **argv) {
    srand(time(NULL));

    if (argc < 2) {
        printf("Usage: %s <message>\n", argv[0]);
        return 1;
    }

    char *message = argv[1];
    int x = (WIDTH - strlen(message) * FONT_SIZE) / 2;
    int y = (HEIGHT - FONT_SIZE) / 2;

    clear_screen();

    // Draw a border around the text box
    draw_rectangle(1, 1, WIDTH, HEIGHT, '█');

    // Print the message inside the text box
    draw_text(message, x, y, FONT_SIZE);

    usleep(500000); // Delay for 5 seconds before exiting

    return 0;
}