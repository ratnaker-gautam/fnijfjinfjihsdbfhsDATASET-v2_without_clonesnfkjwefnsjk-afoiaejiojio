//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Romeo and Juliet
/* C Log Analysis Program in a Romeo and Juliet Style */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1000000 // Maximum size of the log file
#define MAX_WORD_SIZE 100 // Maximum size of a word
#define MAX_NUM_WORDS 10000 // Maximum number of unique words to store

struct WordFrequency {
    char word[MAX_WORD_SIZE];
    int frequency;
};

struct WordFrequency words[MAX_NUM_WORDS];
int numWords = 0;

void readLogFile(char *filename) {
    FILE *file;
    char line[MAX_LOG_SIZE];
    char *word;
    int i;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LOG_SIZE, file)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].frequency++;
                    break;
                }
            }
            if (i == numWords) {
                if (numWords >= MAX_NUM_WORDS) {
                    printf("Maximum number of unique words reached.\n");
                    break;
                }
                strcpy(words[numWords].word, word);
                words[numWords].frequency = 1;
                numWords++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
}

void printWordFrequencies() {
    int i;

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        exit(1);
    }

    readLogFile(argv[1]);
    printWordFrequencies();

    return 0;
}

/* End of C Log Analysis Program in a Romeo and Juliet Style */