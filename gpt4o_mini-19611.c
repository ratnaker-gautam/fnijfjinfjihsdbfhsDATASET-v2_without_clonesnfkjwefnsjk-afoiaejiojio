//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 200
#define POSITIVE_WORDS_FILE "positive-words.txt"
#define NEGATIVE_WORDS_FILE "negative-words.txt"

char* trim_whitespace(char* str) {
    char* end;

    while (*str == ' ') str++;
    if (*str == 0) return str;

    end = str + strlen(str) - 1;
    while (end > str && *end == ' ') end--;

    *(end + 1) = 0;

    return str;
}

int load_words(const char* filename, char words[MAX_WORDS][MAX_WORD_LENGTH]) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    int count = 0;
    while (fgets(words[count], MAX_WORD_LENGTH, file) && count < MAX_WORDS) {
        words[count][strcspn(words[count], "\n")] = 0; // Remove newline
        count++;
    }

    fclose(file);
    return count;
}

int is_word_in_list(const char* word, char words[MAX_WORDS][MAX_WORD_LENGTH], int word_count) {
    for (int i = 0; i < word_count; i++) {
        if (strcmp(trim_whitespace(word), trim_whitespace(words[i])) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

void analyze_sentiment(const char* text, int* positive_count, int* negative_count, 
                       char positive_words[MAX_WORDS][MAX_WORD_LENGTH], int pos_count, 
                       char negative_words[MAX_WORDS][MAX_WORD_LENGTH], int neg_count) {
    char temp_text[MAX_TEXT_LENGTH];
    strcpy(temp_text, text);
    
    char* token = strtok(temp_text, " ");
    while (token != NULL) {
        if (is_word_in_list(token, positive_words, pos_count)) {
            (*positive_count)++;
        } else if (is_word_in_list(token, negative_words, neg_count)) {
            (*negative_count)++;
        }
        token = strtok(NULL, " ");
    }
}

int main() {
    char positive_words[MAX_WORDS][MAX_WORD_LENGTH];
    char negative_words[MAX_WORDS][MAX_WORD_LENGTH];
    
    int positive_count = 0, negative_count = 0;

    int pos_count = load_words(POSITIVE_WORDS_FILE, positive_words);
    int neg_count = load_words(NEGATIVE_WORDS_FILE, negative_words);

    char text[MAX_TEXT_LENGTH];

    printf("Enter the text for sentiment analysis (end with EOF or an empty line):\n");
    while (fgets(text, sizeof(text), stdin)) {
        if (strcmp(trim_whitespace(text), "") == 0) {
            break; // Empty line, ending input
        }

        positive_count = 0;
        negative_count = 0;

        analyze_sentiment(text, &positive_count, &negative_count, positive_words, pos_count, negative_words, neg_count);

        printf("\nSentiment Analysis Results:\n");
        printf("Positive words count: %d\n", positive_count);
        printf("Negative words count: %d\n", negative_count);
        
        if (positive_count > negative_count) {
            printf("Overall sentiment: Positive\n");
        } else if (negative_count > positive_count) {
            printf("Overall sentiment: Negative\n");
        } else {
            printf("Overall sentiment: Neutral\n");
        }
    }

    return 0;
}