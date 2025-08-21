//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STRING_SIZE 1000

// Function to remove all vowels from a string
void remove_vowels(char* str) {
    int i, j;
    for (i = 0, j = 0; i < strlen(str); i++) {
        if (isalpha(str[i])) {
            if (tolower(str[i])!= 'a' && tolower(str[i])!= 'e' && tolower(str[i])!= 'i' && tolower(str[i])!= 'o' && tolower(str[i])!= 'u') {
                str[j++] = str[i];
            }
        }
    }
    str[j] = '\0';
}

// Function to reverse a string
void reverse_string(char* str) {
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
    char* word_start = str;
    while (*word_start!= '\0') {
        if (isspace(*word_start)) {
            count++;
            word_start++;
        } else {
            word_start++;
        }
    }
    return count;
}

int main() {
    char input_string[MAX_STRING_SIZE];
    printf("Enter a string: ");
    fgets(input_string, MAX_STRING_SIZE, stdin);
    remove_vowels(input_string);
    reverse_string(input_string);
    int num_words = count_words(input_string);
    printf("Modified string: %s\n", input_string);
    printf("Number of words: %d\n", num_words);
    return 0;
}