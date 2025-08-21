//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare_word_counts(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;

    return strcmp(wc1->word, wc2->word);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE *log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error opening log file: %s\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    WordCount word_counts[MAX_WORD_COUNT];
    int word_count_index = 0;

    while (fgets(line, MAX_LINE_LENGTH, log_file)!= NULL) {
        char *word = strtok(line, " ");
        while (word!= NULL) {
            int i;
            for (i = 0; i < word_count_index; i++) {
                if (strcmp(word, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == word_count_index) {
                if (word_count_index >= MAX_WORD_COUNT) {
                    printf("Maximum number of unique words reached: %d\n", MAX_WORD_COUNT);
                    break;
                }
                strncpy(word_counts[word_count_index].word, word, MAX_WORD_LENGTH - 1);
                word_counts[word_count_index].word[MAX_WORD_LENGTH - 1] = '\0';
                word_counts[word_count_index].count = 1;
                word_count_index++;
            }
            word = strtok(NULL, " ");
        }
    }

    qsort(word_counts, word_count_index, sizeof(WordCount), compare_word_counts);

    printf("Word Count:\n");
    for (int i = 0; i < word_count_index; i++) {
        printf("%-64s %d\n", word_counts[i].word, word_counts[i].count);
    }

    fclose(log_file);
    return 0;
}