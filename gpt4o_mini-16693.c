//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 5000
#define MAX_SENTENCES 100
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char sentences[MAX_SENTENCES][MAX_TEXT_LENGTH];
    int count;
} SentenceArray;

typedef struct {
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int count;
} WordArray;

void initialize_sentence_array(SentenceArray *array) {
    array->count = 0;
}

void initialize_word_array(WordArray *array) {
    array->count = 0;
}

void add_sentence(SentenceArray *array, const char *sentence) {
    if (array->count < MAX_SENTENCES) {
        strncpy(array->sentences[array->count], sentence, MAX_TEXT_LENGTH);
        array->count++;
    }
}

void add_word(WordArray *array, const char *word) {
    if (array->count < MAX_WORDS) {
        strncpy(array->words[array->count], word, MAX_WORD_LENGTH);
        array->count++;
    }
}

void tokenize_sentences(const char *text, SentenceArray *sentences) {
    char *temp = strdup(text);
    char *token = strtok(temp, ".!?");
    while (token != NULL) {
        add_sentence(sentences, token);
        token = strtok(NULL, ".!?");
    }
    free(temp);
}

void tokenize_words(const char *sentence, WordArray *words) {
    char *temp = strdup(sentence);
    char *token = strtok(temp, " ");
    while (token != NULL) {
        // Remove punctuation and convert to lower case
        char clean_word[MAX_WORD_LENGTH];
        int j = 0;
        for (int i = 0; token[i] != '\0'; i++) {
            if (isalpha(token[i]) || isdigit(token[i])) {
                clean_word[j++] = tolower(token[i]);
            }
        }
        clean_word[j] = '\0';
        add_word(words, clean_word);
        token = strtok(NULL, " ");
    }
    free(temp);
}

int main() {
    char input_text[MAX_TEXT_LENGTH];
    printf("Enter the text to summarize (up to %d characters). Finish with EOF:\n", MAX_TEXT_LENGTH - 1);
    if (fgets(input_text, sizeof(input_text), stdin) == NULL) {
        printf("No input provided.\n");
        return EXIT_FAILURE;
    }

    SentenceArray sentences;
    WordArray words;
    initialize_sentence_array(&sentences);
    initialize_word_array(&words);
    
    tokenize_sentences(input_text, &sentences);

    printf("\nTokenized Sentences:\n");
    for (int i = 0; i < sentences.count; i++) {
        printf("   %d: %s\n", i + 1, sentences.sentences[i]);
        tokenize_words(sentences.sentences[i], &words);
    }

    printf("\nTokenized Words:\n");
    for (int i = 0; i < words.count; i++) {
        printf("   %s\n", words.words[i]);
    }

    // Simulate a rudimentary summary by taking the first sentence and the top few unique words
    printf("\nSummary:\n");
    if (sentences.count > 0) {
        printf("   First Sentence: %s\n", sentences.sentences[0]);
    }
    
    printf("   Unique Keywords:\n");
    for (int i = 0; i < words.count && i < 5; i++) {
        printf("      %s\n", words.words[i]);
    }

    return EXIT_SUCCESS;
}