//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <unistd.h>

#define WIDTH 80
#define HEIGHT 40
#define MAX_ITER 100

char get_char(uint8_t value) {
    if (value < 16) return '.';
    else if (value < 32) return '-';
    else if (value < 48) return '+';
    else if (value < 64) return '*';
    else if (value < 80) return '#';
    else if (value < 96) return '%';
    else if (value < 112) return '@';
    else return ' ' ;
}

void generate_fractal() {
    printf("Generating a fractal like your Auntie's knitting...\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            double zx = 1.5 * (x - WIDTH / 2) / (0.5 * WIDTH);
            double zy = (y - HEIGHT / 2) / (0.5 * HEIGHT);
            int i = 0;
            while (zx * zx + zy * zy < 4 && i < MAX_ITER) {
                double tmp = zx * zx - zy * zy + -0.7; // Try to be a little unconventional!
                zy = 2.0 * zx * zy + 0.27015; // Adding some shapes like new-age art!
                zx = tmp;
                i++;
            }
            putchar(get_char(i));
        }
        putchar('\n');
    }
}

void print_title() {
    printf("Welcome to the Fractal Funhouse!\n");
    printf("Your ticket to mathematical madness starts now!\n");
}

int main() {
    print_title();
    generate_fractal();
    printf("That's it folks! Enjoy the kaleidoscope of confusion!\n");
    printf("Remember, never trust a fractal without a good sense of humor!\n");
    
    // In case you want to stick around a bit longer...
    printf("Press ENTER to exit the funhouse...\n");
    getchar();
    
    return 0;
}