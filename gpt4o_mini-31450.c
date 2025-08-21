//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void toLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int isPunctuation(char c) {
    return (ispunct(c) && c != '\'');
}

void cleanWord(char *word) {
    char *p = word;
    while (*p && isPunctuation(*p)) p++;    // Skip leading punctuation
    char *q = word;
    while (*p) {
        *q++ = *p++;
    }
    *q = '\0';
    p = q - 1; 
    while (p >= word && isPunctuation(*p)) {
        p--;    // Remove trailing punctuation
    }
    *(p + 1) = '\0';
}

int findWord(WordFrequency *words, int count, const char *word) {
    for (int i = 0; i < count; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void addOrUpdateWord(WordFrequency *words, int *count, const char *word) {
    int index = findWord(words, *count, word);
    if (index != -1) {
        words[index].frequency++;
    } else {
        strcpy(words[*count].word, word);
        words[*count].frequency = 1;
        (*count)++;
    }
}

void sortWordFrequencies(WordFrequency *words, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (words[j].frequency < words[j + 1].frequency) {
                WordFrequency temp = words[j];
                words[j] = words[j + 1];
                words[j + 1] = temp;
            }
        }
    }
}

void printWordFrequencies(WordFrequency *words, int count) {
    printf("Word Frequency Count:\n");
    for (int i = 0; i < count; i++) {
        printf("'%s' : %d\n", words[i].word, words[i].frequency);
    }
}

int main() {
    WordFrequency words[MAX_WORDS];
    int count = 0;
    char input[MAX_WORD_LENGTH];

    printf("Enter text (type 'exit' to finish):\n");

    while (1) {
        fgets(input, MAX_WORD_LENGTH, stdin);
        // Remove newline character if present
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break;
        }

        // Convert to lowercase
        toLowercase(input);

        // Split the input on spaces to get words
        char *token = strtok(input, " ");
        while (token != NULL) {
            cleanWord(token);
            if (strlen(token) > 0) {
                addOrUpdateWord(words, &count, token);
            }
            token = strtok(NULL, " ");
        }
    }

    // Sort and print word frequencies
    sortWordFrequencies(words, count);
    printWordFrequencies(words, count);

    return 0;
}