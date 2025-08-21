//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 1000000 // Maximum number of words in the ebook
#define MAX_WORD_LENGTH 100 // Maximum length of a word

// Struct to represent a word in the ebook
typedef struct {
    char word[MAX_WORD_LENGTH]; // Word itself
    int count; // Count of occurrences
} Word;

// Function to compare two words (for sorting)
int compareWords(const void *a, const void *b) {
    const Word *wordA = a;
    const Word *wordB = b;

    return strcmp(wordA->word, wordB->word);
}

// Function to read the ebook from a file and count the occurrences of each word
void readEbook(const char *filename, Word *words) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word)!= EOF) {
        int i;
        for (i = 0; i < MAX_WORDS && words[i].word[0]!= '\0'; i++) {
            if (strcmp(word, words[i].word) == 0) {
                words[i].count++;
                break;
            }
        }
        if (i == MAX_WORDS) {
            printf("Too many unique words in the ebook.\n");
            exit(1);
        }
    }

    fclose(file);
}

// Function to print the top N most frequent words in the ebook
void printTopWords(Word *words, int n) {
    qsort(words, MAX_WORDS, sizeof(Word), compareWords);

    printf("Top %d most frequent words:\n", n);
    for (int i = 0; i < n && words[i].word[0]!= '\0'; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <ebook_file> <top_n_words>\n", argv[0]);
        return 1;
    }

    Word words[MAX_WORDS];
    memset(words, 0, sizeof(Word) * MAX_WORDS);

    readEbook(argv[1], words);
    printTopWords(words, atoi(argv[2]));

    return 0;
}