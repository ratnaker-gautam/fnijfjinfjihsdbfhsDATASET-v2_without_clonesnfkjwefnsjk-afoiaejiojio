//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 50

typedef struct Word {
    char *word;
    int count;
} Word;

Word words[MAX_WORDS];
int num_words = 0;

void toLowerCase(char *str) {
    int i = 0;
    while (str[i]) {
        str[i] = tolower(str[i]);
        i++;
    }
}

int isPalindrome(char *str) {
    int left = 0;
    int right = strlen(str) - 1;
    while (left < right) {
        if (str[left++] != str[right--]) {
            return 0;
        }
    }
    return 1;
}

void processLine(char *line) {
    char *token = strtok(line, " \t\n\r,.;:!?");
    while (token != NULL) {
        if (num_words >= MAX_WORDS) {
            printf("Error: too many words\n");
            return;
        }
        toLowerCase(token);
        words[num_words].word = malloc(strlen(token) + 1);
        strcpy(words[num_words].word, token);
        words[num_words].count = 1;
        num_words++;
        token = strtok(NULL, " \t\n\r,.;:!?");
    }
}

void processFile(FILE *fp) {
    char line[WORD_LENGTH];
    while (fgets(line, sizeof(line), fp) != NULL) {
        processLine(line);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    processFile(fp);

    printf("\nWord count:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    printf("\nPalindromic words:\n");
    for (int i = 0; i < num_words; i++) {
        if (isPalindrome(words[i].word)) {
            printf("%s\n", words[i].word);
        }
    }

    for (int i = 0; i < num_words; i++) {
        free(words[i].word);
    }

    fclose(fp);
    return 0;
}