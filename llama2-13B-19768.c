//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: happy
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

// Function to capitalize the first letter of each word
void capitalize_words(char *str) {
    int i, j;

    for (i = 0, j = 0; str[i] != '\0'; i++) {
        if (str[i] == ' ' || str[i] == '\n') {
            j = i + 1;
        } else {
            str[j] = toupper(str[i]);
            j++;
        }
    }
}

// Function to remove duplicate words
void remove_duplicates(char *str) {
    int i, j;
    char temp[50];

    for (i = 0, j = 0; str[i] != '\0'; i++) {
        if (str[i] == ' ' || str[i] == '\n') {
            continue;
        }
        strcpy(temp, str + i);
        if (strchr(str + i, temp) == NULL) {
            str[j] = temp[0];
            j++;
        }
    }
}

int main() {
    char str[MAX_LENGTH];
    char *p;
    int i, j;

    // Ask the user for a string
    printf("Enter a string: ");
    fgets(str, MAX_LENGTH, stdin);

    // Reverse the string
    reverse_string(str);

    // Capitalize the first letter of each word
    capitalize_words(str);

    // Remove duplicate words
    remove_duplicates(str);

    // Print the processed string
    printf("Processed string: %s\n", str);

    return 0;
}