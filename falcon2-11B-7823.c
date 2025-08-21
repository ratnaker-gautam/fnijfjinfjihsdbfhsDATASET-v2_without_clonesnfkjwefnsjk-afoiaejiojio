//Falcon2-11B DATASET v1.0 Category: Haunted House Simulator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

void init_screen() {
    printf("\033[2J"); // Clear the screen
    printf("\033[H"); // Move to top-left corner
    printf("\033[1;1H"); // Move to top-left corner again
}

void draw_grid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf(" ");
        }
        printf("\n");
    }
}

void print_haunted_house() {
    printf("\n");
    draw_grid();
    printf("A");
    draw_grid();
    printf("B");
    draw_grid();
    printf("C");
    draw_grid();
    printf("D");
    draw_grid();
    printf("E");
    draw_grid();
    printf("F");
    draw_grid();
    printf("G");
    draw_grid();
    printf("H");
    draw_grid();
    printf("I");
    draw_grid();
    printf("J");
    draw_grid();
    printf("K");
    draw_grid();
    printf("L");
    draw_grid();
    printf("M");
    draw_grid();
    printf("N");
    draw_grid();
    printf("O");
    draw_grid();
    printf("P");
    draw_grid();
    printf("Q");
    draw_grid();
    printf("R");
    draw_grid();
    printf("S");
    draw_grid();
    printf("T");
    draw_grid();
    printf("U");
    draw_grid();
    printf("V");
    draw_grid();
    printf("W");
    draw_grid();
    printf("X");
    draw_grid();
    printf("Y");
    draw_grid();
    printf("Z");
    draw_grid();
}

int main() {
    srand(time(NULL));
    init_screen();
    print_haunted_house();
    return 0;
}