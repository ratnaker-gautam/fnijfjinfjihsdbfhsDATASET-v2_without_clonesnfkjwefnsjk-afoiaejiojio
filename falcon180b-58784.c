//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void parse_log_file(FILE *log_file, WordFrequency *word_frequencies) {
    char line[1024];
    char word[MAX_WORD_LENGTH];
    int word_length = 0;
    int i = 0;

    while (fgets(line, sizeof(line), log_file)!= NULL) {
        for (int j = 0; j < strlen(line); j++) {
            if (isalpha(line[j])) {
                word[word_length] = tolower(line[j]);
                word_length++;
            } else {
                word[word_length] = '\0';
                for (int k = 0; k < i; k++) {
                    if (strcmp(word_frequencies[k].word, word) == 0) {
                        word_frequencies[k].count++;
                        break;
                    }
                }
                if (i == MAX_WORD_LENGTH) {
                    printf("Error: Too many unique words in log file.\n");
                    exit(1);
                }
                strcpy(word_frequencies[i].word, word);
                word_frequencies[i].count = 1;
                i++;
                word_length = 0;
            }
        }
    }
}

void print_word_frequencies(WordFrequency *word_frequencies) {
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        if (word_frequencies[i].count > 0) {
            printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE *log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    WordFrequency word_frequencies[MAX_WORD_LENGTH];
    memset(word_frequencies, 0, sizeof(word_frequencies));

    parse_log_file(log_file, word_frequencies);

    print_word_frequencies(word_frequencies);

    fclose(log_file);

    return 0;
}