//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: Cyberpunk
// Welcome to the neon-soaked, chrome-clad streets of Night City, where words dance in a perpetual symphony.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define our cybernetic word counter
typedef struct {
    char* word;
    int count;
} Word;

// Initialize our word count matrix
Word* word_matrix = NULL;
int word_count = 0;

// Parse the input text into individual words
void parse_text(const char* text) {
    char* token = strtok((char*) text, " ,.-\n");
    while (token != NULL) {
        // Convert the token to lowercase for consistency
        for (int i = 0; i < strlen(token); i++) {
            token[i] = tolower(token[i]);
        }

        // Search for the word in our matrix or add it if not found
        int found = 0;
        for (int i = 0; i < word_count; i++) {
            if (strcmp(word_matrix[i].word, token) == 0) {
                word_matrix[i].count++;
                found = 1;
                break;
            }
        }

        if (!found) {
            word_matrix = realloc(word_matrix, (word_count + 1) * sizeof(Word));
            word_matrix[word_count].word = strdup(token);
            word_matrix[word_count].count = 1;
            word_count++;
        }

        token = strtok(NULL, " ,.-\n");
    }
}

// Sort the word matrix in descending order of frequency
void sort_matrix() {
    for (int i = 0; i < word_count - 1; i++) {
        for (int j = 0; j < word_count - i - 1; j++) {
            if (word_matrix[j].count < word_matrix[j + 1].count) {
                Word temp = word_matrix[j];
                word_matrix[j] = word_matrix[j + 1];
                word_matrix[j + 1] = temp;
            }
        }
    }
}

// Display the top 10 most frequent words
void display_top10() {
    printf("\n\nThe Top 10 Most Frequent Words in the Text:\n\n");
    for (int i = 0; i < 10 && i < word_count; i++) {
        printf("%s - %d\n", word_matrix[i].word, word_matrix[i].count);
    }
}

// Free the allocated memory
void cleanup() {
    for (int i = 0; i < word_count; i++) {
        free(word_matrix[i].word);
    }
    free(word_matrix);
}

int main(int argc, char** argv) {
    // Welcome the user to the neon-drenched metropolis
    printf("Welcome to Night City, where the words dance in digital rain.\n");
    printf("Let's analyze the lexical landscape of your text.\n\n");

    // Get the input text from the user
    char text[1024];
    printf("Enter your text:\n");
    fgets(text, sizeof(text), stdin);

    // Parse the text into individual words
    parse_text(text);

    // Sort the word matrix in descending order of frequency
    sort_matrix();

    // Display the top 10 most frequent words
    display_top10();

    // Clean up the allocated memory
    cleanup();

    return 0;
}