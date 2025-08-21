//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

// Struct to hold word frequency data
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

// Function to split a line of text into words
void split_line(char *line, WordFrequency *words) {
    char *word = strtok(line, ",.!?;:");
    while (word!= NULL) {
        int length = strlen(word);
        if (length > 0 && length <= MAX_WORD_LENGTH) {
            strcpy(words->word, word);
            words->frequency++;
        }
        word = strtok(NULL, ",.!?;:");
    }
}

// Function to sort words by frequency in descending order
int compare_words(const void *a, const void *b) {
    WordFrequency *word1 = (WordFrequency *)a;
    WordFrequency *word2 = (WordFrequency *)b;
    return word2->frequency - word1->frequency;
}

// Function to print word frequency data
void print_word_frequency(WordFrequency *words, int num_words) {
    qsort(words, num_words, sizeof(WordFrequency), compare_words);
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

// Function to read log file and count word frequencies
void analyze_log_file(FILE *log_file, WordFrequency *words) {
    char line[MAX_LINE_LENGTH];
    int num_words = 0;
    while (fgets(line, MAX_LINE_LENGTH, log_file)!= NULL) {
        split_line(line, words);
        num_words++;
    }
    print_word_frequency(words, num_words);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }
    FILE *log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }
    WordFrequency words[MAX_WORD_LENGTH];
    analyze_log_file(log_file, words);
    fclose(log_file);
    return 0;
}