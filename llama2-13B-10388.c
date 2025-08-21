//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

// Define a function to print a cheerful message
void print_cheerful_message(void) {
    printf("Woohoo! It's a beautiful day in the neighborhood!\n");
    printf("The sun is shining bright, and the birds are singing their hearts out!\n");
    printf("Life is good, and we're all here to celebrate it! 🎉\n");
}

// Define a function to reverse a string
void reverse_string(char *str) {
    char *ptr1, *ptr2;
    int len = strlen(str);

    // Reverse the string
    for (int i = 0; i < len; i++) {
        ptr1 = str + i;
        ptr2 = str + len - i - 1;
        *ptr1 = *ptr2;
    }
}

// Define a function to replace all occurrences of a word in a string
void replace_word(char *str, char *old_word, char *new_word) {
    char *ptr1, *ptr2;
    int len = strlen(str);

    // Replace all occurrences of the old word
    for (int i = 0; i < len; i++) {
        ptr1 = str + i;
        if (strcmp(ptr1, old_word) == 0) {
            *ptr1 = *new_word;
        }
    }
}

int main() {
    // Declare variables
    char str[100];
    char old_word[10];
    char new_word[10];

    // Ask the user for a string
    printf("Enter a string: ");
    fgets(str, 100, stdin);

    // Ask the user for an old word
    printf("Enter an old word: ");
    fgets(old_word, 10, stdin);

    // Ask the user for a new word
    printf("Enter a new word: ");
    fgets(new_word, 10, stdin);

    // Reverse the string
    reverse_string(str);

    // Replace all occurrences of the old word with the new word
    replace_word(str, old_word, new_word);

    // Print the modified string
    printf("The modified string is: %s\n", str);

    // Print a cheerful message
    print_cheerful_message();

    return 0;
}