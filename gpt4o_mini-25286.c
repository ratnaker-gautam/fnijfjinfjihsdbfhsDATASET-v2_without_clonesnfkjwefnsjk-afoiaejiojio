//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void print_love_message() {
    printf("💖 Welcome to the Palindrome Checker! 💖\n");
    printf("In this sacred journey, we shall discover if your word,\n");
    printf("or phrase, is a testament of love, reflecting back upon itself.\n");
    printf("May our hearts beat in synchrony as we explore the beauty of palindromes!\n\n");
}

void to_lower_case(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

void remove_non_alpha(char *str, char *cleaned) {
    int index = 0;
    for (int i = 0; str[i]; i++) {
        if (isalpha((unsigned char)str[i])) {
            cleaned[index++] = str[i];
        }
    }
    cleaned[index] = '\0'; // Make sure we null-terminate the cleaned string
}

int is_palindrome(char *str) {
    int length = strlen(str);
    for (int i = 0; i < length / 2; i++) {
        if (str[i] != str[length - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // It's a palindrome
}

int main() {
    print_love_message();

    char input[256];
    char cleaned[256];

    printf("Please whisper your word or phrase to me: ");
    fgets(input, sizeof(input), stdin);
    
    // Remove the newline character if it's present at the end
    input[strcspn(input, "\n")] = 0;

    // Lodge the spirits into lowercase
    to_lower_case(input);

    // Clean the input to contain only alphabetic characters
    remove_non_alpha(input, cleaned);

    // Check if it is indeed a palindrome
    if (is_palindrome(cleaned)) {
        printf("💞 Oh, my darling! Your expression is a perfect palindrome! 💞\n");
    } else {
        printf("💔 Alas! Your words do not reflect the essence of love nor palindromic beauty. 💔\n");
    }

    // Romantic farewell
    printf("\nAs we part ways, remember that love often reflects itself,\n");
    printf("just like the beautiful palindromes we hold dear.\n");
    printf("Until we meet again, cherish the symmetry of your sentiments!\n\n");
    
    return 0;
}