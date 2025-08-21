//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define SIZE 10

void print_magic_square(int magic_square[SIZE][SIZE], int side_length) {
    int i, j, sum = 0;

    for (i = 0; i < side_length; i++) {
        for (j = 0; j < side_length; j++) {
            sum = i > j ? i + j : i - j;
            magic_square[i][j] = sum * 2 + 1;
            printf("%2d ", magic_square[i][j]);
        }
        printf("\n");
    }
}

void randomize_numbers(int numbers[SIZE], int side_length) {
    int i, j, temp, rand_num;

    srand(time(NULL));

    for (i = 0; i < side_length; i++) {
        for (j = i + 1; j < side_length; j++) {
            rand_num = rand() % (2 * side_length * side_length);
            while (numbers[rand_num / side_length] != 0) {
                rand_num = rand() % (2 * side_length * side_length);
            }
            temp = numbers[i];
            numbers[i] = numbers[rand_num / side_length];
            numbers[rand_num / side_length] = temp;
        }
    }
}

int main() {
    int arithmetic_square[SIZE][SIZE], random_numbers[SIZE];
    int side_length = SIZE;

    memset(arithmetic_square, 0, sizeof(arithmetic_square));
    memset(random_numbers, 0, sizeof(random_numbers));

    printf("Magic Arithmetic Square:\n");
    print_magic_square(arithmetic_square, side_length);
    printf("\nRandom Numbers:\n");

    randomize_numbers(random_numbers, side_length);

    for (int i = 0; i < side_length; i++) {
        int random_number = random_numbers[i];
        int row = random_number / side_length, col = random_number % side_length;

        int sum1 = 0, sum2 = 0;

        for (int j = 0; j < side_length; j++) {
            sum1 += arithmetic_square[row][j];
            sum2 += arithmetic_square[j][col];
        }

        if (sum1 == sum2) {
            printf("Row %d, Column %d: %d + %d = %d\n", row, col, arithmetic_square[row][col], sum1, sum2);
        } else {
            printf("Row %d, Column %d: NOT a magic sum\n", row, col);
        }
    }

    return 0;
}