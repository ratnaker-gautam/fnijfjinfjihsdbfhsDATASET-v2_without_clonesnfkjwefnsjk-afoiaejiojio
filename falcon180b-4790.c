//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_ROWS 100
#define MAX_COLS 100

// Function to print a given pattern
void print_pattern(int rows, int cols, int pattern_num) {
    int i, j;
    switch (pattern_num) {
        case 1: // Alternate rows of * and space
            for (i = 0; i < rows; i++) {
                for (j = 0; j < cols; j++) {
                    if (i % 2 == 0) {
                        printf("*");
                    } else {
                        printf(" ");
                    }
                }
                printf("\n");
            }
            break;
        case 2: // Checkerboard pattern
            for (i = 0; i < rows; i++) {
                for (j = 0; j < cols; j++) {
                    if ((i + j) % 2 == 0) {
                        printf("*");
                    } else {
                        printf(" ");
                    }
                }
                printf("\n");
            }
            break;
        case 3: // Spiral pattern
            int x = 0, y = 0, dir = 0;
            while (x < rows && y < cols) {
                for (int k = 0; k < 4; k++) {
                    printf("*");
                    if (k == 3) {
                        x++;
                        y++;
                    } else {
                        x += dir == 0? 1 : -1;
                        y += dir == 1? 1 : -1;
                    }
                }
                dir = (dir + 1) % 2;
                printf("\n");
            }
            break;
        default:
            printf("Invalid pattern number.\n");
    }
}

// Function to generate a random pattern number
int generate_pattern_num() {
    int pattern_num = rand() % 3 + 1;
    return pattern_num;
}

int main() {
    int rows, cols;
    printf("Enter the number of rows: ");
    scanf("%d", &rows);
    printf("Enter the number of columns: ");
    scanf("%d", &cols);

    if (rows > MAX_ROWS || cols > MAX_COLS) {
        printf("Invalid input. Maximum number of rows and columns is %d.\n", MAX_ROWS);
        return 1;
    }

    srand(time(NULL));
    int pattern_num = generate_pattern_num();
    print_pattern(rows, cols, pattern_num);

    return 0;
}