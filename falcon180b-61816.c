//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_FIB_NUM 1000
#define COLOR_RESET "\e[0m"
#define COLOR_RED "\e[31m"
#define COLOR_GREEN "\e[32m"
#define COLOR_YELLOW "\e[33m"
#define COLOR_BLUE "\e[34m"
#define COLOR_MAGENTA "\e[35m"
#define COLOR_CYAN "\e[36m"

void draw_fibonacci(int num1, int num2, int spacing, int start_row, int end_row) {
    int row = start_row;
    int col = 0;
    int fib_num = num1;
    while (row <= end_row) {
        if (col == 0) {
            printf(COLOR_RED " %d " COLOR_RESET, fib_num);
            col++;
        } else {
            printf(COLOR_GREEN " %d " COLOR_RESET, spacing);
        }
        row++;
        if (col == 3) {
            col = 0;
            fib_num = num2;
        }
    }
}

void draw_ascii_art(void) {
    printf("\n");
    printf("+-------------------+\n");
    printf("|                    |\n");
    printf("|                    |\n");
    printf("|                    |\n");
    printf("|                    |\n");
    printf("|                    |\n");
    printf("|                    |\n");
    printf("|                    |\n");
    printf("|                    |\n");
    printf("|                    |\n");
    printf("|                    |\n");
    printf("|                    |\n");
    printf("+-------------------+\n");
}

int main(void) {
    srand(time(NULL));
    int num1 = rand() % MAX_FIB_NUM + 1;
    int num2 = rand() % MAX_FIB_NUM + 1;
    int spacing = rand() % 10 + 1;
    int start_row = rand() % HEIGHT + 1;
    int end_row = rand() % HEIGHT + start_row;
    draw_ascii_art();
    draw_fibonacci(num1, num2, spacing, start_row, end_row);
    return 0;
}