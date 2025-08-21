//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_STRING_LENGTH 1000

int main() {
    char input[MAX_STRING_LENGTH];
    char output[MAX_STRING_LENGTH];
    char *token;
    int i, j;

    printf("Welcome to the happiest string manipulation program!\n");
    printf("Please enter a string to manipulate: ");
    fgets(input, MAX_STRING_LENGTH, stdin);

    // Remove leading and trailing whitespace
    for (i = 0; i < strlen(input); i++) {
        if (isspace(input[i])) {
            strcpy(&input[i], &input[i+1]);
            i--;
        }
    }

    // Reverse the string
    for (i = strlen(input)-1, j = 0; i >= 0; i--, j++) {
        output[j] = input[i];
    }
    output[j] = '\0';

    // Print the reversed string
    printf("Your string reversed is: %s\n", output);

    // Convert the string to uppercase
    for (i = 0; i < strlen(input); i++) {
        input[i] = toupper(input[i]);
    }

    // Count the number of words in the string
    token = strtok(input, " ");
    printf("Your string has %d words.\n", 0); // Initialize word count to 0
    while (token!= NULL) {
        printf("The word \"%s\" appears in the string.\n", token);
        token = strtok(NULL, " ");
        printf("Your string has %d words.\n", ++j); // Increment word count
    }

    // Count the number of vowels in the string
    printf("Your string has %d vowels.\n", countVowels(input));

    return 0;
}

int countVowels(char *str) {
    int count = 0;
    char vowels[] = "aeiouAEIOU";
    char *p;

    for (p = str; *p!= '\0'; p++) {
        if (strchr(vowels, tolower(*p))!= NULL) {
            count++;
        }
    }

    return count;
}