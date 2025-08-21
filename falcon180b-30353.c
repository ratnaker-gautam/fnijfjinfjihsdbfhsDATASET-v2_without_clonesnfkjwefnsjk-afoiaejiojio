//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char *word;
    int count;
} WordCount;

void initialize_word_counts(WordCount *word_counts, int num_words) {
    for (int i = 0; i < num_words; i++) {
        word_counts[i].word = (char *)malloc(MAX_WORD_LENGTH);
        word_counts[i].count = 0;
    }
}

void print_word_counts(WordCount *word_counts, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE *log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error opening log file: %s\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    char *token;
    WordCount word_counts[10];
    int num_words = 0;
    initialize_word_counts(word_counts, 10);

    while (fgets(line, MAX_LINE_LENGTH, log_file)!= NULL) {
        num_words = 0;
        token = strtok(line, " ");
        while (token!= NULL) {
            if (num_words >= 10) {
                break;
            }
            int word_length = strlen(token);
            if (word_length > MAX_WORD_LENGTH) {
                word_length = MAX_WORD_LENGTH;
            }
            strncpy(word_counts[num_words].word, token, word_length);
            word_counts[num_words].word[word_length] = '\0';
            word_counts[num_words].count++;
            num_words++;
            token = strtok(NULL, " ");
        }
    }

    print_word_counts(word_counts, num_words);

    fclose(log_file);
    return 0;
}