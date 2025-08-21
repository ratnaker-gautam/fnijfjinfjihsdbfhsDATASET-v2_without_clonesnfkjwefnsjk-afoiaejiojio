//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

int find_word(WordCount words[], int total_words, const char *word) {
    for (int i = 0; i < total_words; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return i; // Return index if found
        }
    }
    return -1; // Not found
}

int add_word(WordCount words[], int total_words, const char *word) {
    int index = find_word(words, total_words, word);
    if (index != -1) {
        words[index].count++;
    } else {
        strcpy(words[total_words].word, word);
        words[total_words].count = 1;
        total_words++;
    }
    return total_words;
}

void print_word_counts(WordCount words[], int total_words) {
    printf("\n🎉 Word Count Summary 🎉\n");
    printf("---------------------------\n");
    for (int i = 0; i < total_words; i++) {
        printf("📖 %s: %d\n", words[i].word, words[i].count);
    }
    printf("---------------------------\n");
}

int main() {
    FILE *file;
    char buffer[256];
    WordCount words[MAX_WORDS];
    int total_words = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Oops! Could not open the file. Please check if it's there!\n");
        return 1;
    }

    while (fgets(buffer, sizeof(buffer), file)) {
        char *token = strtok(buffer, " \n");
        while (token != NULL) {
            to_lowercase(token);
            total_words = add_word(words, total_words, token);
            token = strtok(NULL, " \n");
        }
    }

    fclose(file);
    print_word_counts(words, total_words);
    
    printf("🎊 Thanks for using the word counter! 🎊\n");
    return 0;
}