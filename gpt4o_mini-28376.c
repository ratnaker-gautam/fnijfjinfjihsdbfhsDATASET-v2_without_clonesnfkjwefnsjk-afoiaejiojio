//GPT-4o-mini DATASET v1.0 Category: Word Frequency Counter ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordEntry;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int compare(const void *a, const void *b) {
    WordEntry *word1 = (WordEntry *)a;
    WordEntry *word2 = (WordEntry *)b;
    return strcmp(word1->word, word2->word);
}

void add_word(WordEntry *words, int *size, const char *word) {
    for (int i = 0; i < *size; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    strcpy(words[*size].word, word);
    words[*size].count = 1;
    (*size)++;
}

void print_word_frequencies(WordEntry *words, int size) {
    printf("\nWord Frequency Count:\n");
    for (int i = 0; i < size; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

void read_file_and_count_words(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        return;
    }

    char word[MAX_WORD_LENGTH];
    WordEntry words[MAX_WORDS];
    int size = 0;

    while (fscanf(file, "%49s", word) == 1) {
        to_lowercase(word);
        // Remove punctuation from word
        size_t length = strlen(word);
        if (length > 0) {
            while (length > 0 && !isalpha(word[length - 1])) {
                word[length - 1] = '\0';
                length--;
            }
            if (length > 0) {
                add_word(words, &size, word);
            }
        }
    }

    fclose(file);
    qsort(words, size, sizeof(WordEntry), compare);
    print_word_frequencies(words, size);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    printf("🎉 Word Frequency Counter - Let's Count Some Words! 🎉\n");
    read_file_and_count_words(argv[1]);

    printf("\n💡 Hey, that's it! Never underestimate the power of words! 💡\n");
    return 0;
}