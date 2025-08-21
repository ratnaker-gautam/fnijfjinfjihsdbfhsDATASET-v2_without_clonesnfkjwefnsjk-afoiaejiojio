//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

struct word {
    char word[MAX_WORD_LENGTH];
    int count;
};

void load_words(struct word words[], int num_words) {
    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file words.txt\n");
        exit(1);
    }
    int i = 0;
    while (i < num_words && fscanf(file, "%s", words[i].word)!= EOF) {
        i++;
    }
    fclose(file);
}

void count_words(struct word words[], int num_words, char *text) {
    int i;
    for (i = 0; i < num_words; i++) {
        char *word = words[i].word;
        char *p = strstr(text, word);
        while (p!= NULL) {
            words[i].count++;
            p = strstr(p + 1, word);
        }
    }
}

void print_word_counts(struct word words[], int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    char text[MAX_WORD_LENGTH * 100];
    printf("Enter text to search:\n");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    struct word words[MAX_WORDS];
    int num_words = 0;
    while (num_words < MAX_WORDS && fgets(text, sizeof(text), stdin)!= NULL) {
        char *word = strtok(text, " ");
        while (word!= NULL) {
            if (num_words == MAX_WORDS) {
                printf("Error: too many words\n");
                exit(1);
            }
            strcpy(words[num_words].word, word);
            words[num_words].count = 0;
            num_words++;
            word = strtok(NULL, " ");
        }
    }

    load_words(words, num_words);
    count_words(words, num_words, text);
    print_word_counts(words, num_words);

    return 0;
}