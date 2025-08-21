//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: Donald Knuth
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define WIDTH 100
#define HEIGHT 100

int image[HEIGHT][WIDTH];

void init_image() {
    int i, j;
    for(i=0; i<HEIGHT; i++) {
        for(j=0; j<WIDTH; j++) {
            image[i][j] = 0;
        }
    }
}

void set_pixel(int x, int y) {
    if(x>=0 && x<WIDTH && y>=0 && y<HEIGHT) {
        image[y][x] = 1;
    }
}

void draw_ascii(int x, int y, char c) {
    if(x>=0 && x<WIDTH && y>=0 && y<HEIGHT) {
        if(image[y][x]==1) {
            printf("%c", c);
        } else {
            printf(" ");
        }
    }
}

int main() {
    int i, j;
    init_image();
    set_pixel(0, 0);
    set_pixel(0, HEIGHT-1);
    set_pixel(WIDTH-1, 0);
    set_pixel(WIDTH-1, HEIGHT-1);

    for(i=1; i<HEIGHT-1; i++) {
        for(j=1; j<WIDTH-1; j++) {
            if((i+j)%2==0) {
                set_pixel(j, i);
            }
        }
    }

    for(i=0; i<HEIGHT; i++) {
        for(j=0; j<WIDTH; j++) {
            draw_ascii(j, i, '.');
        }
        printf("\n");
    }

    return 0;
}