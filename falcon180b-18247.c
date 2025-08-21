//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 200
#define HEIGHT 100

char text[WIDTH * HEIGHT];

void init() {
    memset(text, 32, WIDTH * HEIGHT);
}

void draw(int x, int y, char c) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        text[y * WIDTH + x] = c;
    }
}

void draw_string(int x, int y, char* str) {
    while(*str) {
        draw(x, y, *str);
        x++;
        str++;
    }
}

void draw_text(int x, int y, char* text) {
    int i = 0;
    while(text[i]) {
        draw_string(x, y, &text[i]);
        y++;
        if(y >= HEIGHT) {
            y = 0;
            x += 10;
        }
        i += 1;
    }
}

void save_to_file(char* filename) {
    FILE* f = fopen(filename, "w");
    if(f) {
        fwrite(text, 1, WIDTH * HEIGHT, f);
        fclose(f);
    }
}

int main() {
    init();
    draw_text(0, 0, "Hello, world!");
    save_to_file("output.txt");
    return 0;
}