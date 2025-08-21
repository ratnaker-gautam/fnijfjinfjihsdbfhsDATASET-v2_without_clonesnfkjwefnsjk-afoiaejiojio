//MISTRAL-7B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <time.h>

#define WIDTH 50
#define HEIGHT 15
#define MAX_SEQUENCE_LENGTH 45

void print_square(int size) {
    int i;
    for (i = 0; i < size; i++)
        printf("%c", 219);
    printf("\n");
}

void print_triangle(int height, int width) {
    int i, j;
    for (i = 1; i <= height; i++) {
        for (j = 1; j <= width - i; j++)
            printf(" ");
        for (j = 1; j <= 2 * i - 1; j++)
            printf("%c", 218);
        printf("\n");
    }
}

void print_fibonacci_sequence(unsigned long long *sequence, int length) {
    int i;
    int x = 0;
    int y = 1;

    print_triangle(HEIGHT, WIDTH);

    for (i = 0; i < length; i++) {
        printf("%Llu", sequence[i]);
        if (i < WIDTH - 2) {
            printf(" ");
            if (i % 5 == 0) {
                printf("\033[%d;%dH", y, x);
                print_square(WIDTH / 5);
                x += WIDTH / 5;
                y += 2;
            }
        }
    }

    printf("\033[%d;%dH%s\n", y + 1, WIDTH / 2, "Press any key to exit.");
}

int main() {
    clock_t start;
    unsigned long long fibonacci[MAX_SEQUENCE_LENGTH];
    int length = 0;
    int sequence_input;

    fibonacci[0] = 0;
    fibonacci[1] = 1;

    printf("\033[2J"); // Clear the terminal

    print_triangle(HEIGHT, WIDTH);

    printf("Enter the number of Fibonacci numbers to print: ");
    scanf("%d", &sequence_input);

    if (sequence_input > MAX_SEQUENCE_LENGTH) {
        printf("Error: sequence length exceeds the maximum allowed.\n");
        return 1;
    }

    start = clock();

    for (length = 2; length < sequence_input; length++) {
        fibonacci[length] = fibonacci[length - 1] + fibonacci[length - 2];
    }

    print_fibonacci_sequence(fibonacci, length);

    printf("Elapsed time: %.3f seconds.\n",
           (double)(clock() - start) / CLOCKS_PER_SEC);

    return 0;
}