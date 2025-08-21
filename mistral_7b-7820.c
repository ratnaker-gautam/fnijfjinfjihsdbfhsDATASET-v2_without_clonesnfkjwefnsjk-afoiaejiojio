//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORD_LENGTH 50

// Function to check if a character is alphanumeric
int is_alphanumeric(char c) {
    return (isalnum(c) || isspace(c));
}

// Function to reverse a string
void reverse_string(char *str, int start, int end) {
    char temp;
    while (start < end) {
        temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

// Function to check if a given word is a palindrome
int is_palindrome(char *word) {
    int length = strlen(word);
    if (length <= 1)
        return 1;

    reverse_string(word, 0, length - 1);

    for (int i = 0; i < length / 2; i++) {
        if (tolower(word[i]) != tolower(word[length - i - 1])) {
            return 0;
        }
    }

    return 1;
}

// Function to calculate the probability of a word being a palindrome based on its length
double palindrome_probability(int length) {
    double total_palindromes = 1;
    double total_words = 1;

    for (int i = 0; i < length; i++) {
        total_words *= 26; // 26 letters in the alphabet
        total_palindromes *= (i + 1) * pow(26, i) / (pow(26, i) + pow(26, i));
    }

    return total_palindromes / total_words;
}

// Function to process each line of input
void process_line(char *line) {
    char *token = strtok(line, " ");
    int length = 0;

    while (token != NULL) {
        length = strlen(token);
        double prob = palindrome_probability(length);

        if (is_palindrome(token)) {
            printf("%s is a palindrome and has a probability of %.6f.\n", token, prob);
        } else {
            printf("%s is not a palindrome but has a probability of %.6f.\n", token, prob);
        }

        token = strtok(NULL, " ");
    }
}

int main() {
    clock_t start = clock();

    char line[MAX_WORD_LENGTH * 10];

    printf("Palindrome Checker\n");

    while (fgets(line, sizeof(line), stdin) != NULL) {
        process_line(line);
    }

    clock_t end = clock();
    double time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Total execution time: %.6fs\n", time_taken);

    return 0;
}