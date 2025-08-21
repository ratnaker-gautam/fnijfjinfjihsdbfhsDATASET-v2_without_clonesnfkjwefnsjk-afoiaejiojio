//MISTRAL-7B DATASET v1.0 Category: Text Summarizer ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#define MAX_WORDS 10000
#define WORD_LENGTH 50
#define THRESHOLD 0.6
#define MIN_FREQ 5
#define HASH_SIZE 100001
typedef struct {
    char word[WORD_LENGTH];
    int freq;
} Word;
Word words[MAX_WORDS];
unsigned int hash(char *str) {
    unsigned int hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c; /* hash * 33 + c */
    return hash % HASH_SIZE;
}
void add_word(char *word) {
    unsigned int h = hash(word);
    for (int i = 0; i < words[h].freq; i++) {
        if (strcmp(words[h].word, word) == 0) {
            words[h].freq++;
            return;
        }
    }
    strcpy(words[h].word, word);
    words[h].freq = 1;
}
int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <text_file>\n", argv[0]);
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }
    char word[WORD_LENGTH];
    int total_words = 0;
    while (fscanf(file, "%s%*c", word) != EOF) {
        for (int i = 0; i < WORD_LENGTH; i++)
            word[i] = tolower(word[i]);
        add_word(word);
        total_words++;
    }
    fclose(file);
    int num_summaries = total_words * THRESHOLD;
    printf("Total words: %d\n", total_words);
    int summaries_printed = 0;
    for (int i = 0; i < HASH_SIZE; i++) {
        if (words[i].freq < MIN_FREQ)
            continue;
        if (summaries_printed >= num_summaries)
            break;
        printf("%s (%d)\n", words[i].word, words[i].freq);
        summaries_printed++;
    }
    return 0;
}