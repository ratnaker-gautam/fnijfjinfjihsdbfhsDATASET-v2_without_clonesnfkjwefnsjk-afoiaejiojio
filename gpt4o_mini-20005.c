//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define WIDTH 32
#define HEIGHT 16
#define PIXEL_CHAR 'X'
#define EMPTY_CHAR ' '

void clear_screen() {
    printf("\033[H\033[J");
}

void draw_pixel(int x, int y, char canvas[HEIGHT][WIDTH]) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        canvas[y][x] = PIXEL_CHAR;
    }
}

void draw_canvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            putchar(canvas[y][x]);
        }
        putchar('\n');
    }
}

void initialize_canvas(char canvas[HEIGHT][WIDTH]) {
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            canvas[y][x] = EMPTY_CHAR;
        }
    }
}

void create_shape(char canvas[HEIGHT][WIDTH], const char* shape) {
    int offset = 0;
    for (int y = 0; y < HEIGHT; ++y) {
        for (int x = 0; x < WIDTH; ++x) {
            if (shape[offset] == PIXEL_CHAR) {
                draw_pixel(x, y, canvas);
            }
            offset++;
            if (offset >= strlen(shape)) {
                return;
            }
        }
    }
}

void random_pixels(char canvas[HEIGHT][WIDTH], int count) {
    for (int i = 0; i < count; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        draw_pixel(x, y, canvas);
    }
}

int main() {
    char canvas[HEIGHT][WIDTH];
    const char* heart_shape = 
        "   XXXXXX   \n"
        " XX      XX \n"
        "X          X\n"
        "X          X\n"
        " X        X \n"
        "  X      X  \n"
        "   XXXXXX   \n"; 

    srand(time(NULL));
    initialize_canvas(canvas);
    
    clear_screen();
    create_shape(canvas, heart_shape);
    draw_canvas(canvas);
    
    printf("\nEnter how many random pixels to draw: ");
    int random_count;
    scanf("%d", &random_count);
    
    random_pixels(canvas, random_count);
    clear_screen();
    draw_canvas(canvas);
    
    return 0;
}