//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: high level of detail
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100000

struct word_count {
    char *word;
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_count *word1 = (struct word_count *)a;
    struct word_count *word2 = (struct word_count *)b;
    return strcmp(word1->word, word2->word);
}

void print_word_counts(struct word_count *word_counts, int num_words) {
    qsort(word_counts, num_words, sizeof(struct word_count), compare_words);
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *file;
    char line[1024];
    char *word;
    struct word_count word_counts[MAX_WORDS];
    int num_words = 0;
    int word_len;

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        num_words = 0;
        word = strtok(line, ",.!?;:\"'");
        while (word!= NULL) {
            word_len = strlen(word);
            if (word_len > 0 && isalpha(word[0])) {
                if (num_words >= MAX_WORDS) {
                    printf("Maximum number of unique words exceeded.\n");
                    return 1;
                }
                strcpy(word_counts[num_words].word, word);
                word_counts[num_words].count = 1;
                num_words++;
            }
            word = strtok(NULL, ",.!?;:\"'");
        }
    }

    print_word_counts(word_counts, num_words);

    fclose(file);

    return 0;
}