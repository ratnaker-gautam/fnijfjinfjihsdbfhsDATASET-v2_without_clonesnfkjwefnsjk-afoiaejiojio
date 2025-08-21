//GPT-4o-mini DATASET v1.0 Category: Pixel Art Generator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define WIDTH 32
#define HEIGHT 16
#define PIXEL '#'
#define SPACE ' '

void draw_pixel_art(char art[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", art[i][j]);
        }
        printf("\n");
    }
}

void clear_screen() {
    printf("\033[H\033[J");
}

void generate_pixel_art() {
    char art[HEIGHT][WIDTH];
    memset(art, SPACE, HEIGHT * WIDTH);
    
    // Create a simple smiley face
    art[1][5] = PIXEL;
    art[1][6] = PIXEL;
    art[1][11] = PIXEL;
    art[1][12] = PIXEL;
    
    art[2][4] = PIXEL;
    art[2][13] = PIXEL;
    
    art[3][5] = PIXEL;
    art[3][6] = PIXEL;
    art[3][11] = PIXEL;
    art[3][12] = PIXEL;
    
    art[4][2] = PIXEL;
    art[4][3] = PIXEL;
    art[4][4] = PIXEL;
    art[4][5] = PIXEL;
    
    art[5][2] = PIXEL;
    art[5][3] = PIXEL;
    art[5][4] = PIXEL;
    art[5][5] = SPACE;
    art[5][6] = SPACE;
    art[5][7] = PIXEL;
    art[5][8] = PIXEL;
    art[5][9] = PIXEL;
    
    art[6][4] = SPACE;
    art[6][5] = PIXEL;
    art[6][6] = SPACE;
    art[6][7] = SPACE;
    
    art[7][2] = PIXEL;
    art[7][3] = PIXEL;
    art[7][4] = PIXEL;
    art[7][5] = PIXEL;
    
    art[8][2] = PIXEL;
    art[8][3] = PIXEL;
    
    art[10][0] = PIXEL;
    art[10][1] = PIXEL;
    art[10][2] = PIXEL;
    art[10][3] = PIXEL;
    art[10][4] = PIXEL;
    art[10][5] = PIXEL;
    art[10][6] = PIXEL;
    art[10][7] = PIXEL;
    art[10][8] = PIXEL;
    art[10][9] = PIXEL;
    
    art[11][2] = PIXEL;
    art[11][3] = PIXEL;
    art[11][4] = PIXEL;
    art[11][5] = PIXEL;
    
    draw_pixel_art(art);
}

int main() {
    clear_screen();
    printf("Generating Pixel Art...\n");
    sleep(1);
    
    while (1) {
        generate_pixel_art();
        sleep(2); // pause before regenerating the art
        clear_screen();
    }

    return 0;
}