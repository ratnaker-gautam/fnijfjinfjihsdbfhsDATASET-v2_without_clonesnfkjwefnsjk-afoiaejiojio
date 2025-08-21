//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MY_ARRAY_SIZE 13

int main() {
    int mysteryNumbers[MY_ARRAY_SIZE] = {4, 8, 15};

    srand(time(NULL)); // Seed the random number generator

    for (int i = 3; i < MY_ARRAY_SIZE; i++) {
        mysteryNumbers[i] = rand() % 10 + 1;
    }

    printf("Mystery Numbers:\n");
    for (int i = 0; i < MY_ARRAY_SIZE; i++) {
        printf("%d ", mysteryNumbers[i]);
    }
    printf("\n");

    printf("Square, Cube or Fourth Power:\n");
    for (int i = 0; i < MY_ARRAY_SIZE; i++) {
        int lastDigit = mysteryNumbers[i] % 10;

        switch (lastDigit) {
            case 0:
                printf("Fourth power of %d is %d\n", mysteryNumbers[i], (int)pow(mysteryNumbers[i], 4));
                break;
            case 1:
                printf("Square of %d is %d\n", mysteryNumbers[i], (int)pow(mysteryNumbers[i], 2));
                break;
            case 2:
                printf("Cube of %d is %d\n", mysteryNumbers[i], (int)pow(mysteryNumbers[i], 3));
                break;
            default:
                printf("The last digit of %d is %d, so no special operation for this number.\n", mysteryNumbers[i], lastDigit);
        }
    }

    // Reverse printing of array elements using do-while loop
    printf("\nPrinting array elements in reverse order:\n");
    int index = MY_ARRAY_SIZE - 1;
    do {
        printf("%d ", mysteryNumbers[index]);
        index--;
    } while (index >= 0);

    return 0;
}