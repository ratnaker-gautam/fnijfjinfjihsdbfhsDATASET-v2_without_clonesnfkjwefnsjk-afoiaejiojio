//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAGIC_NUMBER 42

void arithmetic_party(int *numbers, int count) {
    int i, j, k, sum, product, square, square_root;
    char magic_word[20];

    // Set the scene: a colorful party with balloons and streamers
    printf("Welcome to the Arithmetic Party! 🎉\n");
    printf("We have %d party guests today. 🎉\n", count);

    // Introduce the party guests
    for (i = 0; i < count; i++) {
        printf("Meet our guest %d! 🎉\n", numbers[i]);
    }

    // Start the party games! 🎉
    printf("First game: Addition! 🔢\n");
    sum = 0;
    for (i = 0; i < count; i++) {
        sum += numbers[i];
    }
    printf("The total is %d! 🎉\n", sum);

    printf("Next game: Subtraction! 🔳\n");
    for (i = 0; i < count; i++) {
        numbers[i] = numbers[i] - MAGIC_NUMBER;
    }
    printf("The result is %d! 🎉\n", sum);

    printf("Now for the Main Event: Multiplication! 🔹\n");
    product = 1;
    for (i = 0; i < count; i++) {
        product *= numbers[i];
    }
    printf("The product is %d! 🎉\n", product);

    printf("Finally, let's find the Square Root! 🔸\n");
    square_root = 0;
    for (i = 0; i < count; i++) {
        square_root += numbers[i] * numbers[i];
    }
    square_root = sqrt(square_root);
    printf("The square root is %d! 🎉\n", square_root);

    // End the party with a magic word
    sprintf(magic_word, "The magic word is %d! 🎉\n", MAGIC_NUMBER);
    printf("%s", magic_word);
}

int main() {
    int numbers[] = {1, 2, 3, 4, 5};
    int count = sizeof(numbers) / sizeof(numbers[0]);

    arithmetic_party(numbers, count);

    return 0;
}