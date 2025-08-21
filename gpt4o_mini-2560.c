//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000
#define MAX_SUMMARY_LENGTH 300
#define MAX_LINES 500

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

int compare(const void *a, const void *b) {
    return ((WordFrequency *)b)->count - ((WordFrequency *)a)->count;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <input_file.txt>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    WordFrequency wordFreq[MAX_WORDS] = {0};
    int totalWords = 0;
    char word[MAX_WORD_LENGTH];
    char line[MAX_LINES];
    
    while (fgets(line, sizeof(line), file)) {
        to_lowercase(line);
        char *token = strtok(line, " ,.?!;:\n");
        
        while (token) {
            if (strlen(token) > 0) {
                int found = 0;
                for (int i = 0; i < totalWords; i++) {
                    if (strcmp(wordFreq[i].word, token) == 0) {
                        wordFreq[i].count++;
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    strcpy(wordFreq[totalWords].word, token);
                    wordFreq[totalWords].count = 1;
                    totalWords++;
                }
            }
            token = strtok(NULL, " ,.?!;:\n");
        }
    }

    fclose(file);
    
    qsort(wordFreq, totalWords, sizeof(WordFrequency), compare);
    
    printf("Top words used:\n");
    for (int i = 0; i < totalWords && i < 10; i++) {
        printf("%s: %d\n", wordFreq[i].word, wordFreq[i].count);
    }
    
    printf("\nGenerating summary...\n");
    char summary[MAX_SUMMARY_LENGTH] = {0};
    int summaryWordCount = 0;

    for (int i = 0; i < totalWords && summaryWordCount < 50; i++) {
        if (summaryWordCount + strlen(wordFreq[i].word) + 1 < MAX_SUMMARY_LENGTH) {
            if (summaryWordCount > 0) {
                strcat(summary, " ");
            }
            strcat(summary, wordFreq[i].word);
            summaryWordCount += strlen(wordFreq[i].word) + 1;
        }
    }
    
    printf("\nSummary:\n%s\n", summary);
    return 0;
}