//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20
#define SPAM_THRESHOLD 0.8

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void read_words_file(const char* filename, WordCount words[]) {
    FILE* fp;
    char line[MAX_WORD_LEN];
    char* word;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        word = strtok(line, " \t\r\n");
        while (word!= NULL) {
            strcpy(words[hash(word) % MAX_WORDS].word, word);
            words[hash(word) % MAX_WORDS].count++;
            word = strtok(NULL, " \t\r\n");
        }
    }

    fclose(fp);
}

int hash(const char* word) {
    int sum = 0;
    while (*word) {
        sum += *word;
        word++;
    }
    return sum % MAX_WORDS;
}

int is_spam(const char* message, WordCount words[]) {
    int i, j, spam_count = 0;
    char* word;

    for (i = 0; i < strlen(message); i++) {
        if (isalpha(message[i])) {
            word = &message[i];
            while (isalpha(word[0])) {
                word++;
            }
            j = hash(word - i);
            if (words[j].count > 0) {
                spam_count++;
            }
        }
    }

    return (double)spam_count / strlen(message) >= SPAM_THRESHOLD;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s message\n", argv[0]);
        exit(1);
    }

    WordCount words[MAX_WORDS];
    read_words_file("words.txt", words);

    if (is_spam(argv[1], words)) {
        printf("Spam\n");
    } else {
        printf("Not spam\n");
    }

    return 0;
}