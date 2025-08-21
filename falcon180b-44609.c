//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare(const void *a, const void *b) {
    struct word_count *word1 = (struct word_count *)a;
    struct word_count *word2 = (struct word_count *)b;
    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *file;
    char ch;
    char word[MAX_WORD_LENGTH];
    int word_length = 0;
    int num_words = 0;
    struct word_count words[MAX_WORDS];

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            word[word_length++] = tolower(ch);
            if (word_length == MAX_WORD_LENGTH) {
                printf("Error: Word too long\n");
                exit(1);
            }
        } else {
            if (word_length > 0) {
                word[word_length] = '\0';
                if (num_words >= MAX_WORDS) {
                    printf("Error: Too many words\n");
                    exit(1);
                }
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
                word_length = 0;
            }
        }
    }

    if (word_length > 0) {
        word[word_length] = '\0';
        if (num_words >= MAX_WORDS) {
            printf("Error: Too many words\n");
            exit(1);
        }
        strcpy(words[num_words].word, word);
        words[num_words].count = 1;
        num_words++;
    }

    fclose(file);

    qsort(words, num_words, sizeof(struct word_count), compare);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}