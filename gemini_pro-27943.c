//GEMINI-pro DATASET v1.0 Category: File handling ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Open a file for writing
    FILE *file = fopen("poem.txt", "w");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Generate a random number of lines for the poem
    int num_lines = rand() % 10 + 1;

    // Generate a random number of words for each line
    int num_words[num_lines];
    for (int i = 0; i < num_lines; i++) {
        num_words[i] = rand() % 10 + 1;
    }

    // Generate the poem
    for (int i = 0; i < num_lines; i++) {
        // Generate the words for the line
        char words[num_words[i]][20];
        for (int j = 0; j < num_words[i]; j++) {
            // Generate a random word
            int word_length = rand() % 10 + 1;
            for (int k = 0; k < word_length; k++) {
                words[j][k] = (char) (rand() % 26 + 97);
            }
            words[j][word_length] = '\0';
        }

        // Write the line to the file
        fprintf(file, "%s", words[0]);
        for (int j = 1; j < num_words[i]; j++) {
            fprintf(file, " %s", words[j]);
        }
        fprintf(file, "\n");
    }

    // Close the file
    fclose(file);

    return EXIT_SUCCESS;
}