//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024

// Function to reverse a string
void reverse_string(char *str) {
    int i, j;
    char temp;

    for (i = 0; i < strlen(str); i++) {
        temp = str[i];
        str[i] = str[strlen(str) - i - 1];
        str[strlen(str) - i - 1] = temp;
    }
}

// Function to capitalize each word in a sentence
void capitalize_words(char *str) {
    char *token;
    int i, j;

    token = strtok(str, " ");

    while (token != NULL) {
        for (i = 0; token[i] != '\0'; i++) {
            if (token[i] >= 'a' && token[i] <= 'z') {
                token[i] -= 32; // convert to uppercase
            }
        }
        printf("%s ", token);
        token = strtok(NULL, " ");
    }
    printf("\n");
}

int main() {
    char str[MAX_LENGTH];

    // Ask the user for a sentence
    printf("Enter a sentence: ");
    fgets(str, MAX_LENGTH, stdin);

    // Reverse the sentence
    reverse_string(str);

    // Capitalize each word in the sentence
    capitalize_words(str);

    // Print the resulting sentence
    printf("The reversed and capitalized sentence is: %s\n", str);

    return 0;
}