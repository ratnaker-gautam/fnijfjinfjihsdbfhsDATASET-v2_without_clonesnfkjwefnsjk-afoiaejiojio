//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_LENGTH 100

typedef struct Word {
    char text[MAX_LENGTH];
    int count;
} Word;

void to_lower_case(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int find_word(Word words[], int word_count, char *word) {
    for (int i = 0; i < word_count; i++) {
        if (strcmp(words[i].text, word) == 0) {
            return i;
        }
    }
    return -1;
}

void add_word(Word words[], int *word_count, char *word) {
    int index = find_word(words, *word_count, word);
    if (index != -1) {
        words[index].count++;
    } else {
        strcpy(words[*word_count].text, word);
        words[*word_count].count = 1;
        (*word_count)++;
    }
}

void clean_word(char *str) {
    char *p = str;
    while (*p) {
        if (isalpha((unsigned char)*p) || *p == ' ') {
            p++;
        } else {
            *p = '\0';
            break;
        }
    }
}

void count_words(FILE *file) {
    Word words[MAX_WORDS];
    int word_count = 0;
    char word[MAX_LENGTH];
    
    while (fscanf(file, "%99s", word) == 1) {
        to_lower_case(word);
        clean_word(word);
        if (strlen(word) > 0) {
            add_word(words, &word_count, word);
        }
    }

    // Print the words and their frequencies
    printf("Oh, fair Verona! With words we shall play,\n");
    printf("The frequency of each noble word, I shall display:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].text, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Alas! You must provide a text of love and despair,\n");
        printf("In the form of a file, for me to declare!\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        printf("Oh cruel fate! The file cannot be found,\n");
        printf("In the depths of darkness, I must respond!\n");
        return 1;
    }

    count_words(file);
    fclose(file);
    
    return 0;
}