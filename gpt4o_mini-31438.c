//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

struct WordCount {
    char word[MAX_WORD_LENGTH];
    int count;
};

void toLower(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int findWord(struct WordCount *words, int wordCount, const char *word) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void printWordCounts(struct WordCount *words, int wordCount) {
    printf("\n🌟 Word Frequency Count 🌟\n");
    for (int i = 0; i < wordCount; i++) {
        printf("📖 \"%s\": %d\n", words[i].word, words[i].count);
    }
    printf("🎉 End of count! 🎉\n");
}

int main() {
    FILE *file;
    struct WordCount words[MAX_WORDS];
    char word[MAX_WORD_LENGTH];
    int wordCount = 0;

    file = fopen("sample.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "❌ Error: Could not open the file!\n");
        return EXIT_FAILURE;
    }

    while (fscanf(file, "%49s", word) == 1) {
        toLower(word);
        int index = findWord(words, wordCount, word);

        if (index != -1) {
            words[index].count++;
        } else {
            strncpy(words[wordCount].word, word, MAX_WORD_LENGTH);
            words[wordCount].count = 1;
            wordCount++;
        }

        if (wordCount >= MAX_WORDS) {
            fprintf(stderr, "⚠️ Warning: Max word limit reached!\n");
            break;
        }
    }

    fclose(file);
    printWordCounts(words, wordCount);

    return EXIT_SUCCESS;
}