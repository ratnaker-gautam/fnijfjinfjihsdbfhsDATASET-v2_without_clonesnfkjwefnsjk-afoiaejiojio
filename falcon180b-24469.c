//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX 1000

int main() {
    int num, i, j, k, n, c, d, m, sum = 0;
    int fib[MAX];
    char repeat;
    float fractal_value;
    int fractal_num;
    int fractal_size;
    int fractal_color;
    int fractal_shape;
    float fractal_angle;
    int fractal_position;
    int fractal_type;
    int fractal_x, fractal_y;
    int fractal_width, fractal_height;
    int fractal_steps;
    int fractal_step_size;
    int fractal_rotation;

    srand(time(NULL));

    for (i = 0; i < MAX; i++) {
        fib[i] = 0;
    }

    do {
        printf("Enter the number of Fibonacci numbers to generate (1-1000): ");
        scanf("%d", &num);
    } while (num < 1 || num > MAX);

    for (i = 0; i < num; i++) {
        fib[i] = rand() % 1000;
    }

    printf("The first %d Fibonacci numbers are:\n", num);

    for (i = 0; i < num; i++) {
        printf("%d ", fib[i]);
    }

    printf("\n");

    do {
        printf("Do you want to generate another set of Fibonacci numbers? (y/n): ");
        scanf(" %c", &repeat);
    } while (repeat!= 'y' && repeat!= 'n');

    return 0;
}