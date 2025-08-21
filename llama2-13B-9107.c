//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_STR_LEN 100
#define MIN_STR_LEN 5

// Function to generate a random string
void generate_random_string(char *str) {
    int i, j;
    for (i = 0; i < MAX_STR_LEN; i++) {
        j = rand() % 26 + 1; // generate a random character from 'a' to 'z'
        str[i] = j + 'a'; // convert the character to uppercase
    }
}

// Function to shuffle a string
void shuffle_string(char *str) {
    int i, j, temp;
    for (i = 0; i < MAX_STR_LEN - 1; i++) {
        j = rand() % (i + 1);
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to repeat a string
void repeat_string(char *str, int times) {
    int i;
    for (i = 0; i < times; i++) {
        strcat(str, str);
    }
}

int main() {
    char str[MAX_STR_LEN];
    generate_random_string(str);
    printf("Original string: %s\n", str);

    // Shuffle the string
    shuffle_string(str);
    printf("Shuffled string: %s\n", str);

    // Repeat the string
    repeat_string(str, 5);
    printf("Repeated string: %s\n", str);

    return 0;
}