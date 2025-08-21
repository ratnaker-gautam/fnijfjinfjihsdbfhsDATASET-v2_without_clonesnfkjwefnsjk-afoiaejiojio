//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 10000

struct word_t {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compare_words(const void* a, const void* b) {
    struct word_t* word1 = (struct word_t*)a;
    struct word_t* word2 = (struct word_t*)b;

    return strcmp(word1->word, word2->word);
}

void print_word_frequency(struct word_t* words, int num_words) {
    qsort(words, num_words, sizeof(struct word_t), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%d %s\n", words[i].frequency, words[i].word);
    }
}

int main() {
    FILE* file = fopen("input.txt", "r");
    char line[MAX_WORD_LENGTH];
    char* word = NULL;
    struct word_t words[MAX_NUM_WORDS];
    int num_words = 0;

    if (file == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            int word_length = strlen(word);

            if (word_length > MAX_WORD_LENGTH) {
                printf("Error: Word too long!\n");
                return 1;
            }

            for (int i = 0; i < word_length; i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                    word_length = i;
                    break;
                }
            }

            strcpy(words[num_words].word, word);
            words[num_words].frequency = 1;
            num_words++;

            word = strtok(NULL, ",.?!;:");
        }
    }

    print_word_frequency(words, num_words);

    return 0;
}