//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000

struct word_count {
    char word[50];
    int count;
};

void add_word(struct word_count words[], int num_words, char* word) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (num_words >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strcpy(words[num_words].word, word);
    words[num_words].count = 1;
    num_words++;
}

void print_word_counts(struct word_count words[], int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE* file;
    char line[1000];
    char* word;
    struct word_count words[MAX_WORDS];
    int num_words = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, 1000, file)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            add_word(words, num_words, word);
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    print_word_counts(words, num_words);

    return 0;
}