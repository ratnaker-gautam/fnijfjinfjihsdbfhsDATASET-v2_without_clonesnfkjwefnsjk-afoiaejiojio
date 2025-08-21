//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_count *w1 = (struct word_count *)a;
    struct word_count *w2 = (struct word_count *)b;

    return strcmp(w1->word, w2->word);
}

int main(int argc, char **argv) {
    FILE *input_file;
    char line[100];
    char word[MAX_WORD_LENGTH];
    struct word_count words[MAX_WORDS];
    int num_words = 0;

    input_file = fopen("spam_data.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), input_file)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            strcpy(word, token);
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                strcpy(words[num_words].word, word);
                words[num_words].count = 1;
                num_words++;
            }
            token = strtok(NULL, " ");
        }
    }

    qsort(words, num_words, sizeof(struct word_count), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    fclose(input_file);
    return 0;
}