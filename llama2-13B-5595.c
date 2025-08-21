//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: modular
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to print a message on the console
void print_message(const char* message) {
    printf("%s\n", message);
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

// Function to count the number of vowels in a string
int count_vowels(char* str) {
    int count = 0;
    char vowels[] = "aeiou";

    for (int i = 0; str[i] != '\0'; i++) {
        if (strchr(vowels, str[i])) {
            count++;
        }
    }

    return count;
}

int main() {
    char str[] = "Hello World!";
    char* p;

    // Call the print_message function to print a message
    print_message("Hello World!");

    // Call the reverse_string function to reverse the string
    reverse_string(str);

    // Call the count_vowels function to count the number of vowels
    int vowel_count = count_vowels(str);
    printf("The string contains %d vowels.\n", vowel_count);

    // Call the print_message function again to print another message
    print_message("Goodbye!");

    return 0;
}