//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 1024

// Function to reverse a string
void reverse_string(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
    }
}

// Function to count the number of vowels in a string
int count_vowels(char *str) {
    int i, count = 0;

    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] == 'a' || str[i] == 'e' || str[i] == 'i' || str[i] == 'o' || str[i] == 'u') {
            count++;
        }
    }

    return count;
}

// Function to replace all vowels with their corresponding numbers
void replace_vowels(char *str) {
    int i, j;
    char temp;

    for (i = 0, j = 0; str[i] != '\0'; i++) {
        if (str[i] == 'a') {
            temp = '1';
        } else if (str[i] == 'e') {
            temp = '2';
        } else if (str[i] == 'i') {
            temp = '3';
        } else if (str[i] == 'o') {
            temp = '4';
        } else if (str[i] == 'u') {
            temp = '5';
        } else {
            temp = str[i];
        }
        str[j] = temp;
        j++;
    }
    str[j] = '\0';
}

int main() {
    char str[MAX_LENGTH];
    int count;

    // Get the input string from the user
    printf("Enter a string: ");
    fgets(str, MAX_LENGTH, stdin);

    // Reverse the string
    reverse_string(str);

    // Count the number of vowels in the string
    count = count_vowels(str);

    // Replace all vowels with their corresponding numbers
    replace_vowels(str);

    // Print the modified string
    printf("The modified string is: %s\n", str);

    return 0;
}