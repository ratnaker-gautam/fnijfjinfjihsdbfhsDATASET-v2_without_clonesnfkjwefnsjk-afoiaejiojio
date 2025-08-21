//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAGIC_NUMBER 42

void createRandomPassword(char *password, int length) {
    int i, j, k;
    for (i = 0; i < length; i++) {
        password[i] = 'a' + (rand() % 26);
    }
}

int main() {
    char password[50];
    createRandomPassword(password, 15);
    printf("Your randomly generated password is: %s\n", password);

    // Generate a random number between 1 and 100
    int number = rand() % 100 + 1;

    // Check if the number is a prime number
    for (int i = 2; i < number; i++) {
        if (number % i == 0) {
            printf("The number %d is not prime because it is divisible by %d\n", number, i);
            break;
        }
    }

    if (number == 1 || number == 2) {
        printf("The number %d is prime\n", number);
    } else {
        printf("The number %d is not prime\n", number);
    }

    // Generate a random string of 10 characters
    char str[10];
    for (int i = 0; i < 10; i++) {
        str[i] = 'a' + (rand() % 26);
    }

    // Check if the string is a palindrome
    for (int i = 0; i < 10; i++) {
        if (str[i] != str[9 - i]) {
            printf("The string %s is not a palindrome\n", str);
            break;
        }
    }

    if (str[0] == str[9]) {
        printf("The string %s is a palindrome\n", str);
    } else {
        printf("The string %s is not a palindrome\n", str);
    }

    // Generate a random integer between 1 and 100
    int randomInt = rand() % 100 + 1;

    // Check if the integer is a power of 2
    for (int i = 0; i < 10; i++) {
        if (randomInt & (1 << i)) {
            printf("The integer %d is a power of 2\n", randomInt);
            break;
        }
    }

    if (randomInt == 1 || randomInt == 2) {
        printf("The integer %d is a power of 2\n", randomInt);
    } else {
        printf("The integer %d is not a power of 2\n", randomInt);
    }

    // Generate a random float number between 1.0 and 10.0
    float randomFloat = (rand() % 100) / 10.0 + 1.0;

    // Check if the float is an integer
    int intPart = trunc(randomFloat);
    if (randomFloat - intPart == 0.0) {
        printf("The float %f is an integer\n", randomFloat);
    } else {
        printf("The float %f is not an integer\n", randomFloat);
    }

    return 0;
}