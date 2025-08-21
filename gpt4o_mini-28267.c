//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 40
#define HEIGHT 20

void clear_screen() {
    printf("\033[H\033[J"); // ANSI escape codes to clear screen
}

void draw_pixel(int x, int y, char pixel) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;
    printf("\033[%d;%dH%c", y + 1, x + 1, pixel); // Move cursor and draw pixel
}

void draw_square(int x, int y, int size, char pixel) {
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            draw_pixel(x + j, y + i, pixel);
        }
    }
}

void draw_rectangle(int x, int y, int width, int height, char pixel) {
    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            draw_pixel(x + j, y + i, pixel);
        }
    }
}

void draw_circle(int xc, int yc, int radius, char pixel) {
    int x = radius, y = 0;
    int decision_over2 = 1 - x; // Midpoint decision criterion

    while (y <= x) {
        draw_pixel(xc + x, yc + y, pixel);
        draw_pixel(xc + y, yc + x, pixel);
        draw_pixel(xc - y, yc + x, pixel);
        draw_pixel(xc - x, yc + y, pixel);
        draw_pixel(xc - x, yc - y, pixel);
        draw_pixel(xc - y, yc - x, pixel);
        draw_pixel(xc + y, yc - x, pixel);
        draw_pixel(xc + x, yc - y, pixel);
        y++;
        if (decision_over2 <= 0) {
            decision_over2 += 2 * y + 1; // Midpoint is inside or on the circle
        } else {
            x--;
            decision_over2 += 2 * (y - x) + 1; // Midpoint is outside of the circle
        }
    }
}

void draw_pattern() {
    clear_screen();
    draw_square(5, 5, 8, '#');
    draw_rectangle(15, 5, 10, 4, '*');
    draw_circle(25, 10, 4, 'O');
    
    // Draw border
    for (int i = 0; i < WIDTH + 2; ++i) draw_pixel(i, 0, '-');
    for (int i = 0; i < WIDTH + 2; ++i) draw_pixel(i, HEIGHT + 1, '-');
    for (int i = 1; i <= HEIGHT; ++i) draw_pixel(0, i, '|');
    for (int i = 1; i <= HEIGHT; ++i) draw_pixel(WIDTH + 1, i, '|');
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

int main() {
    draw_pattern();

    printf("\nPress 'q' to quit.\n");
    while (!kbhit()) {
        usleep(100000); // Sleep for 100 milliseconds
    }

    char ch = getchar();
    if (ch == 'q') {
        clear_screen();
        printf("Exiting program...\n");
    }

    return 0;
}