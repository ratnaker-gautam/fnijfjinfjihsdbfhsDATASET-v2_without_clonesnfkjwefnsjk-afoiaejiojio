//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64

struct word_count {
    char word[MAX_WORD_SIZE];
    int count;
};

int compare_words(const void* a, const void* b) {
    const struct word_count* word1 = a;
    const struct word_count* word2 = b;
    return strcmp(word1->word, word2->word);
}

void update_word_count(struct word_count* word_count, const char* word) {
    if (word_count->word[0] == '\0') {
        strcpy(word_count->word, word);
        word_count->count = 1;
    } else if (strcmp(word_count->word, word) == 0) {
        word_count->count++;
    }
}

void print_word_counts(struct word_count* word_counts, int num_words) {
    qsort(word_counts, num_words, sizeof(struct word_count), compare_words);
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE* log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error: could not open log file.\n");
        return 1;
    }

    char line[MAX_LINE_SIZE];
    struct word_count word_counts[100];
    int num_words = 0;

    while (fgets(line, MAX_LINE_SIZE, log_file)!= NULL) {
        char* word = strtok(line, " \t\r\n");
        while (word!= NULL) {
            update_word_count(&word_counts[num_words], word);
            num_words++;
            word = strtok(NULL, " \t\r\n");
        }
    }

    fclose(log_file);

    print_word_counts(word_counts, num_words);

    return 0;
}