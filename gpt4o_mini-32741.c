//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 1000
#define MAX_SUMMARY_LENGTH 150

// Structure to hold words and their frequencies.
typedef struct {
    char word[50];
    int frequency;
} WordFrequency;

// Function to strip punctuation from a word.
void strip_punctuation(char *word) {
    int len = strlen(word);
    if (len == 0) return;

    // Remove leading punctuation
    while (len > 0 && ispunct(word[0])) {
        memmove(word, word + 1, len--);
    }

    // Remove trailing punctuation
    while (len > 0 && ispunct(word[len - 1])) {
        word[len - 1] = '\0';
        len--;
    }
}

// Function to process the text and build word frequencies.
int process_text(FILE *file, WordFrequency *words) {
    char line[MAX_LINE_LENGTH];
    int word_count = 0;

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \n");
        while (token) {
            strip_punctuation(token);
            if (strlen(token) > 0) {
                int found = 0;
                for (int i = 0; i < word_count; i++) {
                    if (strcasecmp(words[i].word, token) == 0) {
                        words[i].frequency++;
                        found = 1;
                        break;
                    }
                }
                if (!found && word_count < MAX_WORDS) {
                    strcpy(words[word_count].word, token);
                    words[word_count].frequency = 1;
                    word_count++;
                }
            }
            token = strtok(NULL, " \n");
        }
    }

    return word_count;
}

// Function to generate the summary based on word frequencies.
void generate_summary(WordFrequency *words, int word_count) {
    printf("\n*** Summary ***\n");
    for (int i = 0; i < word_count; i++) {
        if (words[i].frequency > 1) { // Display words used multiple times
            printf("Word: '%s' used %d times.\n", words[i].word, words[i].frequency);
        }
    }
    printf("\nPress any key to see a sample of the summary...\n");
    getchar(); // Wait for user input 
}

// Main function where excitement begins!
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open the file");
        exit(EXIT_FAILURE);
    }

    WordFrequency words[MAX_WORDS];
    int word_count = process_text(file, words);
    
    fclose(file);

    if (word_count > 0) {
        printf("We have gathered %d unique words!\n", word_count);
        generate_summary(words, word_count);
    } else {
        printf("No words were found in the document. It's time for a revamp!\n");
    }

    return 0;
}