//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCES 100
#define MAX_WORDS 200
#define MAX_WORD_LENGTH 20
#define MAX_BUFFER 1024

typedef struct {
    char sentences[MAX_SENTENCES][MAX_BUFFER];
    int sentence_count;
} Text;

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void tokenize_text(const char *filename, Text *text) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }
    
    text->sentence_count = 0;
    while (fgets(text->sentences[text->sentence_count], MAX_BUFFER, file)) {
        text->sentence_count++;
    }
    
    fclose(file);
}

int compare(const void *a, const void *b) {
    return ((WordFrequency *)b)->frequency - ((WordFrequency *)a)->frequency;
}

void count_word_frequencies(Text *text, WordFrequency *word_freq, int *unique_count) {
    char buffer[MAX_BUFFER];
    char *word;
    int i, j;

    for (i = 0; i < text->sentence_count; i++) {
        char *sentence = text->sentences[i];
        to_lowercase(sentence);
        
        word = strtok(sentence, " .,?!;:\n");
        while (word != NULL) {
            for (j = 0; j < *unique_count; j++) {
                if (strcmp(word, word_freq[j].word) == 0) {
                    word_freq[j].frequency++;
                    break;
                }
            }
            if (j == *unique_count) {
                strcpy(word_freq[*unique_count].word, word);
                word_freq[*unique_count].frequency = 1;
                (*unique_count)++;
            }
            word = strtok(NULL, " .,?!;:\n");
        }
    }
    qsort(word_freq, *unique_count, sizeof(WordFrequency), compare);
}

void summarize_text(Text *text, WordFrequency *word_freq, int unique_count) {
    int selected_sentences[MAX_SENTENCES] = {0};
    
    for (int i = 0; i < unique_count && i < 5; i++) { // Select top 5 frequent words
        char *top_word = word_freq[i].word;

        for (int j = 0; j < text->sentence_count; j++) {
            if (strstr(text->sentences[j], top_word) != NULL) {
                selected_sentences[j] = 1; // Mark this sentence as relevant
            }
        }
    }

    printf("\nSummary:\n");
    for (int j = 0; j < text->sentence_count; j++) {
        if (selected_sentences[j]) {
            printf("%s", text->sentences[j]);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <textfile>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Text text;
    WordFrequency word_freq[MAX_WORDS] = {0};
    int unique_count = 0;

    tokenize_text(argv[1], &text);
    count_word_frequencies(&text, word_freq, &unique_count);
    summarize_text(&text, word_freq, unique_count);

    return EXIT_SUCCESS;
}