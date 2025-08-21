//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAGIC_CONSTANT 42

void math_wizard(int *numbers, int num_numbers, int operation) {
    int i, j, result;
    double average, sum = 0;
    char magic_word[20];

    // Generate a random magic word
    srand(time(NULL));
    for (i = 0; i < 20; i++) {
        magic_word[i] = 'a' + (rand() % 26);
    }

    // Perform the operation on the given numbers
    for (i = 0; i < num_numbers; i++) {
        switch (operation) {
            case '+':
                sum += numbers[i];
                break;
            case '-':
                sum -= numbers[i];
                break;
            case '*':
                sum *= numbers[i];
                break;
            case '/':
                if (numbers[i] == 0) {
                    printf("Error: division by zero!\n");
                    return;
                }
                sum /= numbers[i];
                break;
        }
    }

    // Calculate the average
    average = (double)sum / num_numbers;

    // Print the result and the magic word
    printf("The result of the operation is: %d\n", sum);
    printf("The magic word is: %s\n", magic_word);
}

int main() {
    int numbers[5] = {1, 2, 3, 4, 5};
    int num_numbers = sizeof(numbers) / sizeof(numbers[0]);
    char operation = '+';

    math_wizard(numbers, num_numbers, operation);

    return 0;
}