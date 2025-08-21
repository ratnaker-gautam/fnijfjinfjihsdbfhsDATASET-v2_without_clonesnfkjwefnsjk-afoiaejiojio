//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    int shape = rand() % 4; // generate a random shape
    int size = rand() % 20 + 10; // generate a random size
    int x = rand() % (100 - size) + 1; // generate a random x-coordinate
    int y = rand() % (100 - size) + 1; // generate a random y-coordinate

    switch(shape) {
        case 0: // circle
            for(int i = 0; i < size; i++) {
                for(int j = 0; j < size; j++) {
                    if((x + i - size/2) * (x + i - size/2) + (y + j - size/2) * (y + j - size/2) <= size*size) {
                        printf("*");
                    } else {
                        printf(" ");
                    }
                }
                printf("\n");
            }
            break;
        case 1: // square
            for(int i = 0; i < size; i++) {
                for(int j = 0; j < size; j++) {
                    if((i >= x - size/2 && i <= x + size/2) && (j >= y - size/2 && j <= y + size/2)) {
                        printf("*");
                    } else {
                        printf(" ");
                    }
                }
                printf("\n");
            }
            break;
        case 2: // triangle
            for(int i = 0; i < size; i++) {
                for(int j = 0; j < size; j++) {
                    if((i + j <= size/2) && (i >= x - size/2 && i <= x + size/2) && (j >= y - size/2 && j <= y + size/2)) {
                        printf("*");
                    } else {
                        printf(" ");
                    }
                }
                printf("\n");
            }
            break;
        case 3: // diamond
            for(int i = 0; i < size; i++) {
                for(int j = 0; j < size; j++) {
                    if((i + j <= size/2) && (i >= x - size/2 && i <= x + size/2) && (j >= y - size/2 && j <= y + size/2)) {
                        printf("*");
                    } else {
                        printf(" ");
                    }
                }
                printf("\n");
            }
            break;
    }

    return 0;
}