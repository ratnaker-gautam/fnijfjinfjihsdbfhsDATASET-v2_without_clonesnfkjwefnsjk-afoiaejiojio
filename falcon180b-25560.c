//Falcon-180B DATASET v1.0 Category: Text processing ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_WORD_COUNT 1000

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_word_counts(const void *a, const void *b) {
    struct word_count *wc1 = (struct word_count *)a;
    struct word_count *wc2 = (struct word_count *)b;
    return strcmp(wc1->word, wc2->word);
}

void print_word_counts(struct word_count *word_counts, int count) {
    qsort(word_counts, count, sizeof(struct word_count), compare_word_counts);
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    struct word_count word_counts[MAX_WORD_COUNT];
    int word_count = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int found = 0;
            for (int i = 0; i < word_count; i++) {
                if (strcmp(word, word_counts[i].word) == 0) {
                    word_counts[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                if (word_count >= MAX_WORD_COUNT) {
                    printf("Error: maximum word count exceeded.\n");
                    return 1;
                }
                strncpy(word_counts[word_count].word, word, MAX_WORD_LENGTH);
                word_counts[word_count].count = 1;
                word_count++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);
    print_word_counts(word_counts, word_count);

    return 0;
}