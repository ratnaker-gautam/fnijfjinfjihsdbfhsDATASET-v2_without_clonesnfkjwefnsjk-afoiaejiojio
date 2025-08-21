//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define LIST_SIZE 10

typedef struct word {
    char *word;
    size_t length;
} word_t;

void sort_words(word_t *words, int num_words) {
    int i, j, k;
    word_t temp;

    for (i = 0; i < num_words - 1; i++) {
        for (j = i + 1; j < num_words; j++) {
            if (words[i].length > words[j].length) {
                temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }
}

int main() {
    word_t words[LIST_SIZE] = {
        {"hello", 5},
        {"world", 5},
        {"abc", 3},
        {"def", 3},
        {"ghi", 3},
        {"jkl", 3},
        {"mno", 3},
        {"pqr", 3},
        {"stu", 3},
        {"vwx", 3}
    };

    int num_words = sizeof(words) / sizeof(words[0]);

    sort_words(words, num_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s (%zu)\n", words[i].word, words[i].length);
    }

    return 0;
}