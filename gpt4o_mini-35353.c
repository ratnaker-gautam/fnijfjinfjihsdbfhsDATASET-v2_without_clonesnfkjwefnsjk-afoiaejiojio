//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAXLINE 1024

typedef struct {
    char *filename;
    int totalWords;
    int totalSentences;
    float averageWordLength;
} EbookStats;

// Function to count words and sentences in the file
void analyzeEbook(FILE *file, EbookStats *stats) {
    char line[MAXLINE];
    int wordCount = 0, sentenceCount = 0;
    int charCount = 0;
    int totalWordsLength = 0;

    while (fgets(line, sizeof(line), file)) {
        char *word = strtok(line, " \t\n");
        while (word != NULL) {
            if (isalpha(word[0])) {
                wordCount++;
                totalWordsLength += strlen(word);
            }
            charCount += strlen(word);
            word = strtok(NULL, " \t\n");
        }

        // Counting sentences based on '.', '!', and '?'
        for (char *p = line; *p != '\0'; p++) {
            if (*p == '.' || *p == '!' || *p == '?') {
                sentenceCount++;
            }
        }
    }

    stats->totalWords = wordCount;
    stats->totalSentences = sentenceCount;
    stats->averageWordLength = (wordCount > 0) ? (float)totalWordsLength / wordCount : 0;
}

// Function to display ebook stats
void displayStats(EbookStats *stats) {
    printf("Ebook Stats for: %s\n", stats->filename);
    printf("Total Words: %d\n", stats->totalWords);
    printf("Total Sentences: %d\n", stats->totalSentences);
    printf("Average Word Length: %.2f\n", stats->averageWordLength);
}

// Function to display the contents of the ebook
void displayContent(FILE *file) {
    char line[MAXLINE];
    printf("\nEbook Content:\n");
    while (fgets(line, sizeof(line), file)) {
        printf("%s", line);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <ebook_filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    EbookStats stats;
    stats.filename = argv[1];

    FILE *file = fopen(stats.filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    analyzeEbook(file, &stats);
  
    // Reset file pointer to the beginning of the file to read again for content display
    rewind(file);
  
    displayStats(&stats);
    displayContent(file);
  
    fclose(file);
    return EXIT_SUCCESS;
}