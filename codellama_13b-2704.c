//Code Llama-13B DATASET v1.0 Category: Text processing ; Style: multivariable
// A unique C text processing example program in a multivariable style

#include <stdio.h>
#include <string.h>

int main() {
    char text[100];
    char uppercase[100];
    char lowercase[100];
    char punctuation[100];
    char space[100];
    char alphanumeric[100];
    char nonalphanumeric[100];
    char blank[100];

    // Get input from the user
    printf("Enter a text: ");
    fgets(text, 100, stdin);

    // Convert text to uppercase
    for (int i = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            uppercase[i] = toupper(text[i]);
        } else {
            uppercase[i] = text[i];
        }
    }

    // Convert text to lowercase
    for (int i = 0; i < strlen(text); i++) {
        if (isalpha(text[i])) {
            lowercase[i] = tolower(text[i]);
        } else {
            lowercase[i] = text[i];
        }
    }

    // Check for punctuation
    for (int i = 0; i < strlen(text); i++) {
        if (ispunct(text[i])) {
            punctuation[i] = text[i];
        } else {
            punctuation[i] = '\0';
        }
    }

    // Check for space
    for (int i = 0; i < strlen(text); i++) {
        if (isspace(text[i])) {
            space[i] = text[i];
        } else {
            space[i] = '\0';
        }
    }

    // Check for alphanumeric
    for (int i = 0; i < strlen(text); i++) {
        if (isalnum(text[i])) {
            alphanumeric[i] = text[i];
        } else {
            alphanumeric[i] = '\0';
        }
    }

    // Check for nonalphanumeric
    for (int i = 0; i < strlen(text); i++) {
        if (!isalnum(text[i])) {
            nonalphanumeric[i] = text[i];
        } else {
            nonalphanumeric[i] = '\0';
        }
    }

    // Check for blank
    for (int i = 0; i < strlen(text); i++) {
        if (text[i] == '\0') {
            blank[i] = text[i];
        } else {
            blank[i] = '\0';
        }
    }

    // Print results
    printf("Uppercase: %s\n", uppercase);
    printf("Lowercase: %s\n", lowercase);
    printf("Punctuation: %s\n", punctuation);
    printf("Space: %s\n", space);
    printf("Alphanumeric: %s\n", alphanumeric);
    printf("Non-alphanumeric: %s\n", nonalphanumeric);
    printf("Blank: %s\n", blank);

    return 0;
}