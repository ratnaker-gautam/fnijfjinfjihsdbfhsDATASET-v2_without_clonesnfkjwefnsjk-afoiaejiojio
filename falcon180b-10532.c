//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1000
#define MAX_WORD_LENGTH 50
#define MAX_WORD_COUNT 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_log(FILE* log_file, WordCount* word_counts, int max_word_count) {
    char line[MAX_LOG_SIZE];
    char word[MAX_WORD_LENGTH];
    int index = 0;
    while (fgets(line, MAX_LOG_SIZE, log_file)!= NULL) {
        char* token = strtok(line, " ");
        while (token!= NULL) {
            strcpy(word, token);
            for (int i = 0; i < strlen(word); i++) {
                if (word[i] == '.') {
                    word[i] = '\0';
                }
            }
            int found = 0;
            for (int i = 0; i < index; i++) {
                if (strcmp(word_counts[i].word, word) == 0) {
                    word_counts[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                if (index < max_word_count) {
                    strcpy(word_counts[index].word, word);
                    word_counts[index].count = 1;
                    index++;
                }
            }
            token = strtok(NULL, " ");
        }
    }
}

void print_word_counts(WordCount* word_counts, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE* log_file = fopen("logfile.txt", "r");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }
    WordCount word_counts[MAX_WORD_COUNT];
    int word_count = 0;
    read_log(log_file, word_counts, MAX_WORD_COUNT);
    fclose(log_file);
    print_word_counts(word_counts, word_count);
    return 0;
}