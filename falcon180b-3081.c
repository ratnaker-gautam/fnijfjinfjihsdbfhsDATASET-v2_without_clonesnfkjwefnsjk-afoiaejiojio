//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 1000

// Function to remove all vowels from a string
void remove_vowels(char* str) {
    int i, j;
    char vowels[] = "aeiouAEIOU";
    for (i = 0, j = 0; i < strlen(str); i++) {
        if (strchr(vowels, str[i]) == NULL) {
            str[j++] = str[i];
        }
    }
    str[j] = '\0';
}

// Function to reverse a string
void reverse_str(char* str) {
    int i, j;
    char temp;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to count the number of words in a string
int count_words(char* str) {
    int count = 0;
    char* token = strtok(str, " ");
    while (token!= NULL) {
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

// Function to calculate the average length of words in a string
double avg_word_length(char* str) {
    int word_count = count_words(str);
    int word_length_sum = 0;
    char* token = strtok(str, " ");
    while (token!= NULL) {
        word_length_sum += strlen(token);
        token = strtok(NULL, " ");
    }
    return (double)word_length_sum / word_count;
}

int main() {
    char str[MAX_STR_LEN];
    printf("Enter a string: ");
    fgets(str, MAX_STR_LEN, stdin);

    // Remove all vowels from the string
    remove_vowels(str);

    // Reverse the string
    reverse_str(str);

    // Count the number of words in the string
    int word_count = count_words(str);

    // Calculate the average length of words in the string
    double avg_word_length_val = avg_word_length(str);

    printf("String after removing vowels: %s\n", str);
    printf("Number of words in the string: %d\n", word_count);
    printf("Average length of words in the string: %.2f\n", avg_word_length_val);

    return 0;
}