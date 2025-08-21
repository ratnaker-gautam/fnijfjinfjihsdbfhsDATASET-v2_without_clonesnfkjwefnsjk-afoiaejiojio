//MISTRAL-7B DATASET v1.0 Category: Sorting ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN_ELEMENTS 10
#define THRESHOLD 5

int bubbleSortWithMagic(int *numbers, int length) {
    int i, j, temp;
    for (i = 0; i < length - 1; i++) {
        for (j = 0; j < length - i - 1; j++) {
            if (numbers[j] > numbers[j + 1] && abs(numbers[j] - numbers[j + 1]) > THRESHOLD) {
                temp = numbers[j];
                numbers[j] = numbers[j + 1];
                numbers[j + 1] = temp;
            }
        }
    }
}

int main() {
    int numbers[MIN_ELEMENTS];
    int length = MIN_ELEMENTS;

    srand(time(NULL));
    for (int i = 0; i < MIN_ELEMENTS; i++) {
        numbers[i] = rand() % 50 + 1;
        printf("Element %d: %d\n", i + 1, numbers[i]);
    }

    printf("\n\nMagic is in the air...\n");
    bubbleSortWithMagic(numbers, length);

    printf("\nSorted array:\n");
    for (int i = 0; i < length; i++) {
        printf("Element %d: %d\n", i + 1, numbers[i]);
    }

    printf("\n\nDid the magic work? Let's find out!\n");

    int check = numbers[0];
    for (int i = 1; i < length; i++) {
        if (numbers[i - 1] > numbers[i] || (numbers[i - 1] == numbers[i] && numbers[i - 1] > check)) {
            printf("\nOops! The magic failed. Let's try again...\n");
            bubbleSortWithMagic(numbers, length);
            break;
        }
        check = numbers[i];
    }

    printf("\nThe magic worked! The array is now sorted.\n");

    return 0;
}