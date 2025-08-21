//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char *word;
    int count;
} WordCount;

void print_word_counts(WordCount *word_counts, int num_words) {
    printf("Word Counts:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *log_file;
    char line[MAX_LINE_LENGTH];
    char *token;
    char *delimiters = " \t\r\n\f\v";
    WordCount word_counts[100];
    int num_words = 0;

    log_file = fopen("logfile.txt", "r");

    if (log_file == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, log_file)!= NULL) {
        token = strtok(line, delimiters);
        while (token!= NULL) {
            if (num_words >= 100) {
                printf("Too many words in log file.\n");
                exit(1);
            }
            int word_length = strlen(token);
            if (word_length > MAX_WORD_LENGTH) {
                printf("Word too long: %s\n", token);
                exit(1);
            }
            word_counts[num_words].word = strdup(token);
            word_counts[num_words].count = 1;
            num_words++;
            token = strtok(NULL, delimiters);
        }
    }

    print_word_counts(word_counts, num_words);

    fclose(log_file);

    return 0;
}