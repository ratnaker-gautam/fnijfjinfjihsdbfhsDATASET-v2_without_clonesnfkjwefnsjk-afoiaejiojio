//Falcon-180B DATASET v1.0 Category: Educational ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

// Function to count the number of words in a string
int count_words(char* str) {
    int count = 0;
    char* word = strtok(str, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to reverse a string
void reverse_string(char* str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
    }
}

// Function to capitalize the first letter of each word in a string
void capitalize_words(char* str) {
    char* word = strtok(str, " ");
    while (word!= NULL) {
        word[0] = toupper(word[0]);
        strcat(str, word);
        strcat(str, " ");
        word = strtok(NULL, " ");
    }
}

int main() {
    char input_string[MAX_WORD_LENGTH * MAX_WORDS];
    printf("Enter a string: ");
    fgets(input_string, sizeof(input_string), stdin);

    // Remove newline character from input string
    input_string[strcspn(input_string, "\n")] = '\0';

    // Count the number of words in the input string
    int num_words = count_words(input_string);

    // Reverse the input string
    reverse_string(input_string);

    // Capitalize the first letter of each word in the input string
    capitalize_words(input_string);

    printf("The reversed string with capitalized words is:\n%s\n", input_string);

    return 0;
}