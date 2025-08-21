//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The cryptic narrative leads us to the heart of the matter: The Count - a wretched thief of words.

#define MAX_LINE_LENGTH 1024

// Function declarations:
void process_line(const char *line, int *word_count);
void print_final_counts(int total_words);

// The clandestine repository of our findings.
int main() {
    FILE *file;
    char filename[100];
    char line[MAX_LINE_LENGTH];
    int total_words = 0;

    printf("Ah, Watson, we are faced with an enigma...\n");
    printf("To uncover the mystery, please provide the path to the manuscript: ");
    
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = 0; // Remove trailing newline

    // Opening the file to scrutinize its contents.
    file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Alas, the file cannot be located. Please check your path, my dear Watson.\n");
        return EXIT_FAILURE;
    }

    // Gleaning the every last word from the pages.
    while (fgets(line, sizeof(line), file)) {
        process_line(line, &total_words);
    }

    // Concluding our investigation with the final tally.
    fclose(file);
    print_final_counts(total_words);
    
    return EXIT_SUCCESS;
}

// The function processes each line to extract the words with great precision.
void process_line(const char *line, int *word_count) {
    char *token;
    char *line_copy = strdup(line); // Duplicate to avoid modifying original line.
    
    // Tokenize the line using whitespace as the delimiter.
    token = strtok(line_copy, " \t\n");
    while (token != NULL) {
        (*word_count)++;
        token = strtok(NULL, " \t\n");
    }
    
    free(line_copy); // Release the resources used for duplication.
}

// The final verdict is rendered unto us here.
void print_final_counts(int total_words) {
    // The grand revelation:
    printf("As the clock struck midnight, it revealed...\n");
    printf("Total words inscribed in the manuscript: %d\n", total_words);
    printf("It is a curious truth, that the simplest of mysteries can yield the most profound discoveries.\n");
    printf("Remember, Watson, every word is a clue to the next! Until our next adventure!\n");
}