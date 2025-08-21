//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 10000
#define MAX_WORD_SIZE 50

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *log_file = NULL;
    char log_buffer[MAX_LOG_SIZE];
    char *word;
    WordCount word_counts[1000];
    int num_words = 0;

    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    while (fgets(log_buffer, MAX_LOG_SIZE, log_file)!= NULL) {
        word = strtok(log_buffer, " \t\n");
        while (word!= NULL) {
            if (num_words >= 1000) {
                printf("Too many words in log file.\n");
                fclose(log_file);
                return 1;
            }

            strcpy(word_counts[num_words].word, word);
            word_counts[num_words].count = 1;
            num_words++;

            word = strtok(NULL, " \t\n");
        }
    }

    printf("Word\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
    }

    fclose(log_file);
    return 0;
}