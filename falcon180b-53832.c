//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int rand_num(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to swap the values of two variables without using a third variable
void swap(int* a, int* b) {
    *a ^= *b;
    *b ^= *a;
    *a ^= *b;
}

// Function to reverse a string using bitwise operations
void reverse_string(char* str) {
    int len = strlen(str);
    char* start = str;
    char* end = str + len - 1;

    while (start < end) {
        char temp = *start;
        *start++ = *end;
        *end-- = temp;
    }
}

int main() {
    srand(time(NULL));

    int num1 = rand_num(1, 100);
    int num2 = rand_num(1, 100);

    printf("Random numbers: %d and %d\n", num1, num2);

    int max = num1 > num2? num1 : num2;

    for (int i = 0; i <= max; i++) {
        if (i % num1 == 0 && i % num2 == 0) {
            printf("%d is a multiple of both %d and %d\n", i, num1, num2);
        }
    }

    char str1[50] = "Hello, world!";
    char str2[50] = "Bitwise operations are fun!";

    printf("\nStrings before reversal:\n%s\n%s\n", str1, str2);

    reverse_string(str1);
    reverse_string(str2);

    printf("\nStrings after reversal:\n%s\n%s\n", str1, str2);

    return 0;
}