//MISTRAL-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: standalone
#include <stdio.h>
#include <string.h>

#define WIDTH 25
#define HEIGHT 10

typedef struct {
    char text[WIDTH];
    int x, y;
} TextBox;

void initTextBox(TextBox* box, const char* text) {
    strcpy(box->text, text);
    box->x = WIDTH / 2;
    box->y = 0;
}

void printTextBox(const TextBox* box) {
    for (int i = 0; i < WIDTH; i++) {
        if (i < box->x || i >= box->x + strlen(box->text))
            putchar(' ');
        else
            putchar(box->text[i - box->x]);
    }
    printf("\n");
}

void drawRectangle(int x, int y, int w, int h) {
    for (int i = 0; i < w; i++) {
        putchar(i == 0 || i == w - 1 ? '#' : ' ');
        for (int j = 0; j < h; j++) {
            putchar(j == 0 || j == h - 1 || i == 0 || i == w - 1 ? '#' : ' ');
            putchar(' ');
        }
        putchar('\n');
    }
}

int main() {
    TextBox box;
    const char* text = "Hello, World!";

    initTextBox(&box, text);

    putchar('\e[2J'); // Clear screen
    drawRectangle(0, 0, WIDTH, HEIGHT + 2);

    for (int i = 0; i < HEIGHT; i++) {
        printTextBox(&box);
        box.y++;
    }

    return 0;
}