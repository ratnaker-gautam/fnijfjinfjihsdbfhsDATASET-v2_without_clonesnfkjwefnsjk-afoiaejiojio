//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_count *word1 = (struct word_count *)a;
    struct word_count *word2 = (struct word_count *)b;

    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *file;
    char line[1000];
    char *word;
    struct word_count words[MAX_WORDS];
    int num_words = 0;

    if ((file = fopen("text_file.txt", "r")) == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Max number of words reached\n");
                break;
            }

            strcpy(words[num_words].word, word);
            words[num_words].count = 0;

            if (num_words == 0) {
                strcpy(words[num_words].word, "Total");
            }

            num_words++;

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    qsort(words, num_words, sizeof(struct word_count), compare_words);

    printf("Word\tCount\n");
    printf("----\t-----\n");
    printf("Total\t%d\n", num_words);

    for (int i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, "Total")!= 0) {
            printf("%s\t%d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}