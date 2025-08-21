//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define M 10 // magic number

int main() {
    int n = 10; // number of math exercises
    int score = 0; // current score
    int correct = 0; // correct answers

    // exercise 1: calculate the sum of two numbers
    printf("Exercise 1: Calculate the sum of 3 and 5.\n");
    int a = 3, b = 5;
    int sum = 0;
    printf("a = %d, b = %d\n", a, b);
    sum = a + b;
    printf("sum = %d\n", sum);
    score += sum;

    // exercise 2: calculate the product of two numbers
    printf("Exercise 2: Calculate the product of 4 and 9.\n");
    int c = 4, d = 9;
    int product = 0;
    printf("c = %d, d = %d\n", c, d);
    product = c * d;
    printf("product = %d\n", product);
    score += product;

    // exercise 3: calculate the difference of two numbers
    printf("Exercise 3: Calculate the difference of 12 and 8.\n");
    int e = 12, f = 8;
    int difference = 0;
    printf("e = %d, f = %d\n", e, f);
    difference = e - f;
    printf("difference = %d\n", difference);
    score += difference;

    // exercise 4: calculate the modulus of two numbers
    printf("Exercise 4: Calculate the modulus of 17 and 3.\n");
    int g = 17, h = 3;
    int modulus = 0;
    printf("g = %d, h = %d\n", g, h);
    modulus = g % h;
    printf("modulus = %d\n", modulus);
    score += modulus;

    // exercise 5: calculate the power of a number
    printf("Exercise 5: Calculate the power of 2 to the power of 3.\n");
    int i = 2, j = 3;
    int power = 0;
    printf("i = %d, j = %d\n", i, j);
    power = i << j;
    printf("power = %d\n", power);
    score += power;

    // print the final score
    printf("Your final score is: %d\n", score);

    return 0;
}