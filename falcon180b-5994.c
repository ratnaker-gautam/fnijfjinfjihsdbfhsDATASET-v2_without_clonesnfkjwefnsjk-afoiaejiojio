//Falcon-180B DATASET v1.0 Category: Text processing ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

// Function to remove all whitespace characters from a string
void remove_whitespace(char* str) {
    int i, j;
    for (i = 0, j = 0; str[i]; i++) {
        if (!isspace(str[i])) {
            str[j++] = str[i];
        }
    }
    str[j] = '\0';
}

// Function to reverse a string
void reverse_string(char* str) {
    int i, j;
    for (i = strlen(str) - 1, j = 0; i >= j; i--, j++) {
        str[j] = str[i];
    }
}

// Function to check if a string is a palindrome
bool is_palindrome(char* str) {
    int i, j;
    for (i = 0, j = strlen(str) - 1; i < j; i++, j--) {
        if (str[i]!= str[j]) {
            return false;
        }
    }
    return true;
}

// Function to count the number of words in a string
int count_words(char* str) {
    int count = 0;
    char* word = strtok(str, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[1024];
    while (fgets(line, sizeof(line), file)!= NULL) {
        // Remove leading/trailing whitespace from the line
        remove_whitespace(line);

        // Reverse the line
        reverse_string(line);

        // Check if the reversed line is a palindrome
        if (is_palindrome(line)) {
            printf("Palindrome found: %s\n", line);
        }

        // Count the number of words in the original line
        int word_count = count_words(line);
        printf("Number of words: %d\n", word_count);
    }

    fclose(file);
    return 0;
}