//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

// Structure to hold word frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFreq;

// Function to compare two WordFreq structures (for sorting)
int compare(const void *a, const void *b) {
    WordFreq *wf1 = (WordFreq *)a;
    WordFreq *wf2 = (WordFreq *)b;
    return strcmp(wf1->word, wf2->word);
}

// Function to process the text file and count word frequency
int process_file(const char *filename, WordFreq wordFreqs[]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    int totalWords = 0;

    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \n");
        while (token) {
            int found = 0;
            for (int i = 0; i < totalWords; i++) {
                if (strcmp(wordFreqs[i].word, token) == 0) {
                    wordFreqs[i].frequency++;
                    found = 1;
                    break;
                }
            }

            if (!found && totalWords < MAX_WORDS) {
                strcpy(wordFreqs[totalWords].word, token);
                wordFreqs[totalWords].frequency = 1;
                totalWords++;
            }
            
            token = strtok(NULL, " \n");
        }
    }

    fclose(file);
    return totalWords;
}

// Function to display word frequencies
void display_word_frequencies(WordFreq wordFreqs[], int totalWords) {
    printf("\nWord Frequencies:\n");
    for (int i = 0; i < totalWords; i++) {
        printf("%s: %d\n", wordFreqs[i].word, wordFreqs[i].frequency);
    }
}

// Function to sort and display frequencies alphabetically
void sort_and_display(WordFreq wordFreqs[], int totalWords) {
    qsort(wordFreqs, totalWords, sizeof(WordFreq), compare);
    display_word_frequencies(wordFreqs, totalWords);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    WordFreq wordFreqs[MAX_WORDS];
    int totalWords = process_file(argv[1], wordFreqs);
    
    if (totalWords == -1) {
        return EXIT_FAILURE; // Error while processing
    }

    sort_and_display(wordFreqs, totalWords);
    
    return EXIT_SUCCESS;
}