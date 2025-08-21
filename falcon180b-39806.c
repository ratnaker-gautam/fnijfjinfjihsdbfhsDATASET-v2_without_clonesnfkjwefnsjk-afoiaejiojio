//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 1000

// Function to remove all vowels from a string
void removeVowels(char* str) {
    int i = 0, j = 0;
    char vowels[] = "aeiouAEIOU";
    while (str[i]) {
        if (strchr(vowels, str[i]) == NULL) {
            str[j++] = str[i];
        }
        i++;
    }
    str[j] = '\0';
}

// Function to reverse a string
void reverseString(char* str) {
    int i = 0, j = strlen(str) - 1;
    char temp;
    while (i < j) {
        temp = str[i];
        str[i++] = str[j];
        str[j--] = temp;
    }
}

// Function to count the number of words in a string
int countWords(char* str) {
    int count = 0;
    char* word = strtok(str, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to capitalize the first letter of each word in a string
void capitalizeWords(char* str) {
    char* word = strtok(str, " ");
    while (word!= NULL) {
        word[0] = toupper(word[0]);
        strcat(str, word);
        strcat(str, " ");
        word = strtok(NULL, " ");
    }
}

int main() {
    char input[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove vowels
    removeVowels(input);
    printf("String without vowels: %s\n", input);

    // Reverse the string
    reverseString(input);
    printf("Reversed string: %s\n", input);

    // Count the number of words
    int wordCount = countWords(input);
    printf("Number of words: %d\n", wordCount);

    // Capitalize the first letter of each word
    capitalizeWords(input);
    printf("Capitalized string: %s\n", input);

    return 0;
}