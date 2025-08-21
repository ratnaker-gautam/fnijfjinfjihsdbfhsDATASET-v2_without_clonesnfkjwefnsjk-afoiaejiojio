//Falcon-180B DATASET v1.0 Category: Text processing ; Style: romantic
#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<string.h>
#include<stdbool.h>

// Function to check if a string is a palindrome
bool isPalindrome(char* str) {
    int i = 0, j = strlen(str) - 1;
    while (i < j) {
        if (tolower(str[i])!= tolower(str[j])) {
            return false;
        }
        i++;
        j--;
    }
    return true;
}

int main() {
    char* inputString = NULL;
    size_t inputStringSize = 0;
    char* reversedString = NULL;
    size_t reversedStringSize = 0;

    // Read input string from user
    printf("Enter a romantic message for your loved one: ");
    if (getline(&inputString, &inputStringSize, stdin) == -1) {
        fprintf(stderr, "Error reading input string.\n");
        exit(1);
    }

    // Reverse the input string
    reversedStringSize = inputStringSize + 1;
    reversedString = malloc(reversedStringSize * sizeof(char));
    if (reversedString == NULL) {
        fprintf(stderr, "Error allocating memory for reversed string.\n");
        exit(1);
    }
    for (int i = 0; i < inputStringSize; i++) {
        reversedString[reversedStringSize - 1 - i] = tolower(inputString[i]);
    }
    reversedString[reversedStringSize - 1] = '\0';

    // Check if the reversed string is a palindrome
    if (isPalindrome(reversedString)) {
        printf("Your message is a perfect palindrome. Your loved one will surely appreciate your creativity!\n");
    } else {
        printf("Your message is not a palindrome. But don't worry, your loved one will still appreciate the effort you put in.\n");
    }

    // Free memory
    free(inputString);
    free(reversedString);
    return 0;
}