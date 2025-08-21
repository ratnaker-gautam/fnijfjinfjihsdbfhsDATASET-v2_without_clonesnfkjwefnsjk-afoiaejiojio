//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NUMBER 1000000
#define MAX_WORD_LENGTH 20

// Structure to store a number and its word representation
typedef struct {
    int number;
    char word[MAX_WORD_LENGTH];
} number_word;

// Function to calculate the word representation of a number
void get_word_representation(int number, char word[MAX_WORD_LENGTH]) {
    if (number == 0) {
        strcpy(word, "zero");
    } else if (number < 0) {
        strcpy(word, "negative ");
        number = -number;
    } else {
        int i, j;
        for (i = 0, j = 1; j < MAX_WORD_LENGTH; i++, j++) {
            word[i] = '0' + (number % 10);
            number /= 10;
        }
        if (number > 0) {
            word[i] = '1' + (number % 10);
        }
    }
}

// Function to check if a number is a palindrome
int is_palindrome(int number) {
    int rev = 0;
    char word[MAX_WORD_LENGTH];
    get_word_representation(number, word);
    for (int i = 0; i < strlen(word); i++) {
        rev = (rev * 10) + (word[i] - '0');
    }
    return rev == number;
}

// Function to find the first non-palindrome in a list of numbers
int find_first_non_palindrome(int arr[], int n) {
    int i, j;
    for (i = 0; i < n; i++) {
        if (!is_palindrome(arr[i])) {
            return arr[i];
        }
    }
    return -1;
}

int main() {
    int arr[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int n = sizeof(arr) / sizeof(arr[0]);
    int first_non_palindrome = find_first_non_palindrome(arr, n);
    printf("First non-palindrome: %d\n", first_non_palindrome);
    return 0;
}