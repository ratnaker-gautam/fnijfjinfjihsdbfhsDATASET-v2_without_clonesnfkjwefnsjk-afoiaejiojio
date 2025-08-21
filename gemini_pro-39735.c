//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: enthusiastic
// Let's stamp out spam with our C Spam Detection System!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our trusty spam keywords
char *keywords[] = {
    "free", "money", "win", "offer", "click", "now", "limited time", "too good to be true", "too late"
};
int num_keywords = sizeof(keywords) / sizeof(char *);

// Function to check if a string contains a spam keyword
int has_spam_keyword(char *str) {
    for (int i = 0; i < num_keywords; i++) {
        if (strstr(str, keywords[i]) != NULL) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a string contains too many exclamation marks
int has_too_many_exclamation_marks(char *str) {
    int count = 0;
    for (int i = 0; i < strlen(str); i++) {
        if (str[i] == '!') {
            count++;
        }
    }
    return count > 3;
}

// Function to check if a string is in all caps
int is_in_all_caps(char *str) {
    for (int i = 0; i < strlen(str); i++) {
        if (str[i] < 'A' || str[i] > 'Z') {
            return 0;
        }
    }
    return 1;
}

// Main function to detect spam
int main() {
    // Get the input string from the user
    char input[1024];
    printf("Enter the text to check for spam: ");
    scanf("%[^\n]%*c", input);

    // Check for spam keywords, exclamation marks, and all caps
    int is_spam = has_spam_keyword(input) || has_too_many_exclamation_marks(input) || is_in_all_caps(input);

    // Print the result
    if (is_spam) {
        printf("Spam alert! This message is likely spam.\n");
    } else {
        printf("No spam detected. This message is probably safe.\n");
    }

    return 0;
}