//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define M 10 // number of math exercises
#define N 10 // number of numbers in each exercise

// function to generate a random number between 1 and 10
int random_number(void) {
    return (rand() % 10) + 1;
}

// function to generate a random math exercise
void generate_exercise(int *numbers, int exercise_number) {
    int i, j, k;
    for (i = 0; i < N; i++) {
        numbers[i] = random_number();
    }
    for (j = 0; j < N - 1; j++) {
        for (k = j + 1; k < N; k++) {
            if (numbers[j] > numbers[k]) {
                int temp = numbers[j];
                numbers[j] = numbers[k];
                numbers[k] = temp;
            }
        }
    }
    exercise_number++;
}

// function to print the math exercise
void print_exercise(int *numbers, int exercise_number) {
    printf("Exercise %d:\n", exercise_number);
    for (int i = 0; i < N; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");
}

int main(void) {
    int numbers[M][N];
    int exercise_number = 0;

    // generate M math exercises
    for (int i = 0; i < M; i++) {
        generate_exercise(numbers[i], exercise_number);
        exercise_number++;
    }

    // print each math exercise
    for (int i = 0; i < M; i++) {
        print_exercise(numbers[i], exercise_number);
        exercise_number++;
    }

    return 0;
}