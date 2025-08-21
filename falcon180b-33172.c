//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LEN 100
#define MAX_LINE_LEN 1000

typedef struct word_count {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compare_words(const void* a, const void* b) {
    const WordCount* w1 = a;
    const WordCount* w2 = b;
    return strcmp(w1->word, w2->word);
}

void print_word_counts(WordCount* word_counts, int num_words) {
    qsort(word_counts, num_words, sizeof(WordCount), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE* input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    WordCount word_counts[1000];
    int num_words = 0;

    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, input_file)!= NULL) {
        char* token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int token_len = strlen(token);
            if (token_len > MAX_WORD_LEN) {
                token_len = MAX_WORD_LEN;
            }
            strncpy(word_counts[num_words].word, token, MAX_WORD_LEN);
            word_counts[num_words].count = 1;
            num_words++;

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);
    print_word_counts(word_counts, num_words);

    return 0;
}