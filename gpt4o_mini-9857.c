//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 10000
#define MAX_NUM_SENTENCES 100
#define MAX_SENTENCE_LENGTH 200
#define MAX_WORD_LENGTH 50

char *str_to_lower(const char *str) {
    char *lower_str = malloc(strlen(str) + 1);
    if (!lower_str) {
        fprintf(stderr, "Memory allocation error!\n");
        exit(EXIT_FAILURE);
    }
    
    for (int i = 0; str[i]; i++) {
        lower_str[i] = tolower(str[i]);
    }
    lower_str[strlen(str)] = '\0';
    return lower_str;
}

int is_end_of_sentence(char ch) {
    return ch == '.' || ch == '!' || ch == '?';
}

void tokenize_sentences(const char *text, char sentences[MAX_NUM_SENTENCES][MAX_SENTENCE_LENGTH], int *num_sentences) {
    const char *sentence_start = text;
    *num_sentences = 0;

    while (*sentence_start) {
        const char *sentence_end = sentence_start;
        while (*sentence_end && !is_end_of_sentence(*sentence_end)) {
            sentence_end++;
        }
        
        if (*sentence_end) {
            strncpy(sentences[*num_sentences], sentence_start, sentence_end - sentence_start + 1);
            sentences[*num_sentences][sentence_end - sentence_start + 1] = '\0';
            (*num_sentences)++;
            sentence_start = sentence_end + 1;
        } else {
            break;
        }
    }
}

void compute_word_frequencies(const char *text, int *word_freq) {
    char temp_text[MAX_TEXT_LENGTH];
    strcpy(temp_text, text);
    
    char *token = strtok(temp_text, " ,.!?;:\n");
    while (token) {
        char *lower_word = str_to_lower(token);
        int hash_index = abs((int)lower_word[0]) % 256;  // Simple hash based on first character
        word_freq[hash_index]++;
        free(lower_word);
        token = strtok(NULL, " ,.!?;:\n");
    }
}

int score_sentence(const char *sentence, int *word_freq) {
    char temp_sentence[MAX_SENTENCE_LENGTH];
    strcpy(temp_sentence, sentence);

    char *token = strtok(temp_sentence, " ,.!?;:\n");
    int total_score = 0;
    
    while (token) {
        char *lower_word = str_to_lower(token);
        int hash_index = abs((int)lower_word[0]) % 256;
        total_score += word_freq[hash_index];
        free(lower_word);
        token = strtok(NULL, " ,.!?;:\n");
    }

    return total_score;
}

void summarize_text(char sentences[MAX_NUM_SENTENCES][MAX_SENTENCE_LENGTH], int num_sentences, int *word_freq) {
    int sentence_scores[MAX_NUM_SENTENCES] = {0};
    
    for (int i = 0; i < num_sentences; i++) {
        sentence_scores[i] = score_sentence(sentences[i], word_freq);
    }

    // Simple selection of top sentences based score
    for (int i = 0; i < num_sentences; i++) {
        for (int j = 0; j < num_sentences - 1; j++) {
            if (sentence_scores[j] < sentence_scores[j + 1]) {
                int temp_score = sentence_scores[j];
                sentence_scores[j] = sentence_scores[j + 1];
                sentence_scores[j + 1] = temp_score;

                char temp_sentence[MAX_SENTENCE_LENGTH];
                strcpy(temp_sentence, sentences[j]);
                strcpy(sentences[j], sentences[j + 1]);
                strcpy(sentences[j + 1], temp_sentence);
            }
        }
    }

    printf("Summary:\n");
    for (int i = 0; i < (num_sentences < 3 ? num_sentences : 3); i++) {
        printf("%s ", sentences[i]);
    }
    printf("\n");
}

int main() {
    char text[MAX_TEXT_LENGTH];
    char sentences[MAX_NUM_SENTENCES][MAX_SENTENCE_LENGTH];
    int word_freq[256] = {0};
    int num_sentences = 0;

    printf("Enter your text (end with EOF or CTRL+D):\n");
    size_t read_length = fread(text, sizeof(char), MAX_TEXT_LENGTH, stdin);
    text[read_length] = '\0';  // Null-terminate the text

    tokenize_sentences(text, sentences, &num_sentences);
    compute_word_frequencies(text, word_freq);
    
    summarize_text(sentences, num_sentences, word_freq);

    return 0;
}