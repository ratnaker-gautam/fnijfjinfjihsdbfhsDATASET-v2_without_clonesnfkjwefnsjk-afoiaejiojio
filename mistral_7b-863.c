//MISTRAL-7B DATASET v1.0 Category: Dice Roller ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DICE 5
#define SIDES_PER_DICE 6

void roll_dice(int *dice, int num_dice) {
    for (int i = 0; i < num_dice; ++i) {
        dice[i] = rand() % SIDES_PER_DICE + 1;
    }
}

void print_dice(int *dice, int num_dice) {
    for (int i = 0; i < num_dice; ++i) {
        printf("Dice %d rolled a %d\n", i + 1, dice[i]);
    }
}

int main() {
    srand(time(NULL));

    int dice[NUM_DICE];

    roll_dice(dice, NUM_DICE);
    print_dice(dice, NUM_DICE);

    return 0;
}

// Helper function to check if a given number is within a range
int within_range(int num, int min, int max) {
    return (num >= min && num <= max);
}

// Helper function to calculate the sum of an array of integers
int array_sum(int *arr, int size) {
    int sum = 0;

    for (int i = 0; i < size; ++i) {
        sum += arr[i];
    }

    return sum;
}

// Helper function to find the maximum value in an array of integers
int array_max(int *arr, int size) {
    int max = arr[0];

    for (int i = 1; i < size; ++i) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    return max;
}

// Helper function to find the minimum value in an array of integers
int array_min(int *arr, int size) {
    int min = arr[0];

    for (int i = 1; i < size; ++i) {
        if (arr[i] < min) {
            min = arr[i];
        }
    }

    return min;
}

// Helper function to calculate the average of an array of integers
float array_average(int *arr, int size) {
    int sum = array_sum(arr, size);
    return (float) sum / size;
}