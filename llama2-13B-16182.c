//LLAMA2-13B DATASET v1.0 Category: String manipulation ; Style: happy
#include <stdio.h>
#include <string.h>

// Define a function to reverse a string
void reverse_string(char *str) {
    int i, j;
    char temp;

    // Loop through the string from the end to the beginning
    for (i = strlen(str) - 1; i >= 0; i--) {
        // Save the current character in temp
        temp = str[i];

        // Replace the current character with the last character
        str[i] = str[strlen(str) - 1];

        // Move the last character to the end of the string
        str[strlen(str) - 1] = temp;
    }
}

// Define a function to make a string more colorful
void add_colors(char *str) {
    int i;

    // Loop through the string and replace certain characters with their colored versions
    for (i = 0; i < strlen(str); i++) {
        if (str[i] == 'a') {
            str[i] = '🐰';
        } else if (str[i] == 'e') {
            str[i] = '🐱';
        } else if (str[i] == 'o') {
            str[i] = '🐯';
        } else if (str[i] == 'i') {
            str[i] = '🐰';
        }
    }
}

int main() {
    char str[] = "Hello World!";

    // Reverse the string
    reverse_string(str);

    // Add some colors to the string
    add_colors(str);

    // Print the modified string
    printf("%s\n", str);

    return 0;
}