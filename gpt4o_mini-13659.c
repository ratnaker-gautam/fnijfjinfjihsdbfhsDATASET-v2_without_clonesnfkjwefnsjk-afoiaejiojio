//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 1000

void countTextProperties(FILE *file, int *lineCount, int *wordCount, int *charCount);
void findMostFrequentWord(FILE *file, char *mostFrequentWord, int *maxCount);
void convertTextCase(char *text, int toUpper);
void printStatistics(int lines, int words, int chars, char *mostFrequentWord, int freqCount);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Failed to open file");
        return 1;
    }

    int lineCount = 0, wordCount = 0, charCount = 0;
    countTextProperties(file, &lineCount, &wordCount, &charCount);

    // Set file position to beginning for most frequent word calculation
    rewind(file);

    char mostFrequentWord[MAX_WORD_LENGTH];
    int maxCount = 0;
    findMostFrequentWord(file, mostFrequentWord, &maxCount);

    // Print statistics
    printStatistics(lineCount, wordCount, charCount, mostFrequentWord, maxCount);

    // Convert text case example (optional)
    rewind(file);
    char text[MAX_LINE_LENGTH];
    while (fgets(text, sizeof(text), file)) {
        convertTextCase(text, 1);
        printf("%s", text);  // Print the uppercase version of whole text
    }

    fclose(file);
    return 0;
}

void countTextProperties(FILE *file, int *lineCount, int *wordCount, int *charCount) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        (*lineCount)++;
        (*charCount) += strlen(line);

        char *token = strtok(line, " \t\n");
        while (token != NULL) {
            (*wordCount)++;
            token = strtok(NULL, " \t\n");
        }
    }
}

void findMostFrequentWord(FILE *file, char *mostFrequentWord, int *maxCount) {
    char *words[MAX_WORDS];
    int wordFreq[MAX_WORDS] = {0};
    int totalWords = 0;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, " \t\n");
        while (token != NULL) {
            int found = 0;
            for (int i = 0; i < totalWords; i++) {
                if (strcmp(words[i], token) == 0) {
                    wordFreq[i]++;
                    found = 1;
                    break;
                }
            }
            if (!found && totalWords < MAX_WORDS) {
                words[totalWords] = strdup(token);
                wordFreq[totalWords]++;
                totalWords++;
            }
            token = strtok(NULL, " \t\n");
        }
    }

    for (int i = 0; i < totalWords; i++) {
        if (wordFreq[i] > *maxCount) {
            *maxCount = wordFreq[i];
            strcpy(mostFrequentWord, words[i]);
        }
        free(words[i]);
    }
}

void convertTextCase(char *text, int toUpper) {
    for (int i = 0; text[i]; i++) {
        if (toUpper) {
            text[i] = toupper(text[i]);
        } else {
            text[i] = tolower(text[i]);
        }
    }
}

void printStatistics(int lines, int words, int chars, char *mostFrequentWord, int freqCount) {
    printf("Text Properties:\n");
    printf("Lines: %d\n", lines);
    printf("Words: %d\n", words);
    printf("Characters: %d\n", chars);
    printf("Most Frequent Word: '%s' (occurrences: %d)\n", mostFrequentWord, freqCount);
}