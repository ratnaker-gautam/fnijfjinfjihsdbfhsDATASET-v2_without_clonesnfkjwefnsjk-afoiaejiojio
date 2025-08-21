//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORDS 1000

typedef struct WordCount {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void to_lower_case(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int find_word(WordCount *wordCounts, int n, char *word) {
    for (int i = 0; i < n; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void insert_word(WordCount *wordCounts, int *n, char *word) {
    int index = find_word(wordCounts, *n, word);
    if (index != -1) {
        wordCounts[index].count++;
    } else {
        strcpy(wordCounts[*n].word, word);
        wordCounts[*n].count = 1;
        (*n)++;
    }
}

void print_word_counts(WordCount *wordCounts, int n) {
    printf("\n=== The Scroll of Word Counts ===\n");
    printf("| %-25s | %-6s |\n", "Word", "Count");
    printf("|---------------------------|-------|\n");
    for (int i = 0; i < n; i++) {
        printf("| %-25s | %-6d |\n", wordCounts[i].word, wordCounts[i].count);
    }
    printf("|---------------------------|-------|\n");
    printf("=== End of Scroll ===\n");
}

void process_text_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Alas! The file '%s' could not be found.\n", filename);
        return;
    }
    
    WordCount wordCounts[MAX_WORDS];
    int n = 0;
    char word[MAX_WORD_LENGTH];

    while (fscanf(file, "%49s", word) != EOF) {
        to_lower_case(word);
        // Strip punctuation from word (for simplicity, we assume basic punctuation here)
        for (int i = strlen(word) - 1; i >= 0; i--) {
            if (!isalpha(word[i])) {
                word[i] = '\0';
            } else {
                break;
            }
        }
        if (strlen(word) > 0) {
            insert_word(wordCounts, &n, word);
        }
    }

    fclose(file);
    print_word_counts(wordCounts, n);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Hark! Ye must provide the path to a text file containing the tales of old.\n");
        return 1;
    }

    printf("Greetings, noble scribe! Let us unveil the tales of yore from: %s\n", argv[1]);
    process_text_file(argv[1]);

    return 0;
}