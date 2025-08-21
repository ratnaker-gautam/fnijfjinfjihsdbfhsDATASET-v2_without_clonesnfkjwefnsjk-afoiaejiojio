//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_SENTENCES 100
#define WORD_LEN 100

typedef struct {
    char word[WORD_LEN];
    int count;
} WordCount;

typedef struct {
    char sentence[1024];
    int score;
} SentenceScore;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int is_word_char(char c) {
    return isalnum(c) || c == '\'' || c == '-';
}

int compare_words(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;
    return wordB->count - wordA->count; // Descending order
}

int compare_sentences(const void *a, const void *b) {
    SentenceScore *sentA = (SentenceScore *)a;
    SentenceScore *sentB = (SentenceScore *)b;
    return sentB->score - sentA->score; // Descending order
}

void load_text(const char *filename, char *text) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    fread(text, sizeof(char), 10240, file);
    fclose(file);
}

void tokenize_text(char *text, WordCount *word_counts, int *word_count, SentenceScore *sentence_scores, int *sentence_count) {
    char *sentence = strtok(text, ".");
    while (sentence != NULL) {
        // Clean and score the sentence
        int score = 0;
        char *word = strtok(sentence, " ,\n");
        while (word != NULL) {
            char lower_word[WORD_LEN];
            strcpy(lower_word, word);
            to_lowercase(lower_word);
            
            // Update word count
            int found = 0;
            for (int i = 0; i < *word_count; i++) {
                if (strcmp(word_counts[i].word, lower_word) == 0) {
                    word_counts[i].count++;
                    found = 1;
                    score++;
                    break;
                }
            }
            if (!found && *word_count < MAX_WORDS) {
                strcpy(word_counts[*word_count].word, lower_word);
                word_counts[*word_count].count = 1;
                score++;
                (*word_count)++;
            }
            word = strtok(NULL, " ,\n");
        }
        
        // Store the sentence score
        if (*sentence_count < MAX_SENTENCES) {
            strcpy(sentence_scores[*sentence_count].sentence, sentence);
            sentence_scores[*sentence_count].score = score;
            (*sentence_count)++;
        }
        
        sentence = strtok(NULL, ".");
    }
}

void print_summary(WordCount *word_counts, int word_count, SentenceScore *sentence_scores, int sentence_count) {
    // Sort words based on frequency
    qsort(word_counts, word_count, sizeof(WordCount), compare_words);
    
    // Sort sentences based on score
    qsort(sentence_scores, sentence_count, sizeof(SentenceScore), compare_sentences);
    
    printf("Top words:\n");
    for (int i = 0; i < (word_count < 10 ? word_count : 10); i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
    
    printf("\nTop sentences:\n");
    for (int j = 0; j < (sentence_count < 5 ? sentence_count : 5); j++) {
        printf("%s (score: %d)\n", sentence_scores[j].sentence, sentence_scores[j].score);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char text[10240] = {0};
    load_text(argv[1], text);
    
    WordCount word_counts[MAX_WORDS] = {0};
    SentenceScore sentence_scores[MAX_SENTENCES] = {0};
    int word_count = 0, sentence_count = 0;

    tokenize_text(text, word_counts, &word_count, sentence_scores, &sentence_count);
    
    print_summary(word_counts, word_count, sentence_scores, sentence_count);

    return 0;
}