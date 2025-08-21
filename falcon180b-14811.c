//Falcon-180B DATASET v1.0 Category: Text processing ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a word
#define MAX_WORD_LENGTH 100

// Function to split a string into words
void split_string(char* str, char** words) {
    char* token = strtok(str, " ");
    int word_count = 0;

    while (token!= NULL) {
        words[word_count] = token;
        word_count++;
        token = strtok(NULL, " ");
    }
}

// Function to reverse the order of words in a string
void reverse_words(char* str) {
    char* words[MAX_WORD_LENGTH];
    int num_words = 0;

    // Split the string into words
    split_string(str, words);

    // Reverse the order of the words
    for (int i = num_words - 1; i >= 0; i--) {
        strcat(str, words[i]);
        if (i > 0) {
            strcat(str, " ");
        }
    }
}

// Function to reverse the order of lines in a file
void reverse_lines(FILE* file) {
    char line[MAX_WORD_LENGTH];

    // Read the file line by line
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        // Reverse the order of words in each line
        reverse_words(line);
        printf("%s", line);
    }
}

int main() {
    // Open the input file
    FILE* input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    // Reverse the order of lines in the input file
    reverse_lines(input_file);

    // Close the input file
    fclose(input_file);

    return 0;
}