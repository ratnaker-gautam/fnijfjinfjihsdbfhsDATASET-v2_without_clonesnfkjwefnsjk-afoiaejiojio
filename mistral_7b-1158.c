//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to reverse a string
void reverse_string(char *str) {
    int i = 0, j = strlen(str) - 1;
    char temp;

    while (i < j) {
        temp = str[i];
        str[i] = str[j];
        str[j] = temp;
        i++;
        j--;
    }
}

int main() {
    FILE *input_file = NULL, *output_file = NULL;
    char buffer[1024];
    char word[100];
    int count = 0;

    // Open input file
    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        perror("Error opening input file");
        return EXIT_FAILURE;
    }

    // Open output file
    output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        perror("Error opening output file");
        fclose(input_file);
        return EXIT_FAILURE;
    }

    // Read input file line by line
    while (fgets(buffer, sizeof(buffer), input_file)) {
        // Tokenize the line into words
        char *token = strtok(buffer, " \t\n\r.,;:!?");
        while (token != NULL) {
            // Copy the word to the word array
            strcpy(word, token);

            // Remove newline character if present
            if (word[strlen(word) - 1] == '\n') {
                word[strlen(word) - 1] = '\0';
            }

            // Reverse the word
            reverse_string(word);

            // Write the reversed word to the output file
            fprintf(output_file, "%s ", word);

            // Get next word
            token = strtok(NULL, " \t\n\r.,;:!?");
            count++;
        }
    }

    // Close input and output files
    fclose(input_file);
    fclose(output_file);

    // Print the number of words reversed
    printf("Reversed %d words from input.txt and wrote to output.txt\n", count);

    return EXIT_SUCCESS;
}