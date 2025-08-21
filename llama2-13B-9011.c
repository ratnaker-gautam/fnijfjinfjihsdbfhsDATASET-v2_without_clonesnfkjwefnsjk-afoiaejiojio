//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MIN_VALUE -1000000
#define MAX_VALUE 1000000

int main() {
    int i, j, k;
    char str[MAX_LENGTH];
    char buffer[MAX_LENGTH];
    int num[MAX_LENGTH];
    int sum = 0;

    srand(time(NULL));

    printf("Welcome to the Invasive C Math Program!\n");

    // Exercise 1: Randomly Generate a String
    for (i = 0; i < MAX_LENGTH; i++) {
        num[i] = rand() % 26 + 1;
        str[i] = num[i] + 'a';
    }

    printf("Your randomly generated string is: %s\n", str);

    // Exercise 2: Reverse the String
    for (i = 0; i < MAX_LENGTH; i++) {
        j = MAX_LENGTH - i - 1;
        buffer[i] = str[j];
    }

    printf("Your reversed string is: %s\n", buffer);

    // Exercise 3: Calculate the Sum of the Characters
    for (i = 0; i < MAX_LENGTH; i++) {
        sum += (int)str[i] - 'a' + 1;
    }

    printf("The sum of the characters in your string is: %d\n", sum);

    // Exercise 4: Check if the String is a Palindrome
    for (i = 0; i < MAX_LENGTH; i++) {
        j = i;
        while (j < MAX_LENGTH && str[j] == str[i]) {
            j++;
        }
        if (j == i) {
            printf("Your string is a palindrome!\n");
            break;
        }
    }

    return 0;
}