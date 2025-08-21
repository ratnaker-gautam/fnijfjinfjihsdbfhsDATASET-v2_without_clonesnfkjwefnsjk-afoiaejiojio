//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX 1000
#define WIDTH 80
#define HEIGHT 50
#define DELAY 1000

int fibonacci[MAX];
int sequence[MAX];
int index = 0;

void generate_fibonacci() {
    fibonacci[0] = 0;
    fibonacci[1] = 1;
    for (int i = 2; i < MAX; i++) {
        fibonacci[i] = fibonacci[i-1] + fibonacci[i-2];
    }
}

void generate_sequence() {
    for (int i = 0; i < MAX; i++) {
        sequence[i] = fibonacci[i];
    }
}

void print_fibonacci() {
    printf("\n");
    for (int i = 0; i < MAX; i++) {
        printf("%d ", fibonacci[i]);
    }
    printf("\n");
}

void print_sequence() {
    printf("\n");
    for (int i = 0; i < MAX; i++) {
        printf("%d ", sequence[i]);
    }
    printf("\n");
}

void visualize_fibonacci() {
    printf("\n");
    printf("Visualizing Fibonacci Sequence...\n");
    printf("\n");
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < sequence[i]; j++) {
            printf("*");
        }
        printf("\n");
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    generate_fibonacci();
    generate_sequence();
    print_fibonacci();
    print_sequence();
    visualize_fibonacci();
    return 0;
}