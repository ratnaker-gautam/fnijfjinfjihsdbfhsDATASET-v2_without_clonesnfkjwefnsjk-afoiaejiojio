//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUMBERS 10

void dreamSequence(float *numbers, int size) {
    for (int i = 0; i < size; i++) {
        if (numbers[i] < 1.0f) {
            numbers[i] *= 10.0f; // Floating thoughts turn bigger
            printf("In a magical forest, %0.2f transformed into %.2f\n", numbers[i], numbers[i]);
        } else {
            numbers[i] /= 2.0f; // Some shadows floated away
            printf("As the sun rose, %0.2f shrank to %.2f\n", numbers[i] * 2.0f, numbers[i]);
        }
    }
}

void sort(float *array, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (array[j] > array[j + 1]) {
                float temp = array[j];
                array[j] = array[j + 1];
                array[j + 1] = temp;
                printf("The winds murmured, swapping %.2f and %.2f\n", array[j + 1], array[j]);
            }
        }
    }
}

void displayNumbers(float *numbers, int size) {
    printf("In this uncanny dimension of %.2f realms, our order is:\n", (float)size);
    for (int i = 0; i < size; i++) {
        printf("[%d] %.2f ", i + 1, numbers[i]);
        if (i == size - 1) printf(" - The final countdown!\n");
    }
}

int main() {
    srand(time(NULL));
    float numbers[NUMBERS];

    // Like stars falling, we gather numbers
    printf("Gathering numbers from the cosmic void...\n");
    for (int i = 0; i < NUMBERS; i++) {
        numbers[i] = (float)(rand() % 100) / 10.0f; // Ranging from 0.0 to 9.9
        printf("A new number has emerged: %.2f\n", numbers[i]);
    }

    // The dream sequence begins
    dreamSequence(numbers, NUMBERS);

    // The swirling dance of sorting
    puts("And now, the refuses to be ordered...");
    sort(numbers, NUMBERS);

    // The grand display
    displayNumbers(numbers, NUMBERS);

    // The curtain falls
    printf("As the curtain closes, the echoes of sorted numbers linger...\n");
    return 0;
}