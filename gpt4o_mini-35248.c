//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 1024
#define MAX_POSITIVE_WORDS 100
#define MAX_NEGATIVE_WORDS 100

// Function to convert a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to load words from a given file into an array
int load_words(const char *filename, char words[][20]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open words file");
        return -1;
    }
    int count = 0;
    while (fgets(words[count], 20, file) && count < MAX_POSITIVE_WORDS) {
        words[count][strcspn(words[count], "\n")] = '\0'; // Remove newline
        count++;
    }
    fclose(file);
    return count;
}

// Function to analyze the sentiment of a given text
int analyze_sentiment(const char *text, char positive_words[][20], int pos_count,
                      char negative_words[][20], int neg_count) {
    int score = 0;
    char temp_text[MAX_TEXT_LENGTH];

    strcpy(temp_text, text);
    to_lowercase(temp_text);

    char *token = strtok(temp_text, " ");
    while (token != NULL) {
        for (int i = 0; i < pos_count; i++) {
            if (strcmp(token, positive_words[i]) == 0) {
                score++;
            }
        }
        for (int i = 0; i < neg_count; i++) {
            if (strcmp(token, negative_words[i]) == 0) {
                score--;
            }
        }
        token = strtok(NULL, " ");
    }

    return score;
}

// Function to interpret and print the sentiment score
void interpret_sentiment(int score) {
    if (score > 0) {
        printf("The sentiment is positive with a score of %d.\n", score);
    } else if (score < 0) {
        printf("The sentiment is negative with a score of %d.\n", score);
    } else {
        printf("The sentiment is neutral with a score of 0.\n");
    }
}

int main() {
    char positive_words[MAX_POSITIVE_WORDS][20];
    char negative_words[MAX_NEGATIVE_WORDS][20];
    
    int pos_count = load_words("positive_words.txt", positive_words);
    int neg_count = load_words("negative_words.txt", negative_words);
    
    if (pos_count == -1 || neg_count == -1) {
        exit(EXIT_FAILURE);
    }

    char input_text[MAX_TEXT_LENGTH];
    printf("Enter the text for sentiment analysis:\n");
    fgets(input_text, MAX_TEXT_LENGTH, stdin);
    input_text[strcspn(input_text, "\n")] = '\0'; // Remove newline

    int sentiment_score = analyze_sentiment(input_text, positive_words, pos_count,
                                            negative_words, neg_count);

    interpret_sentiment(sentiment_score);

    return 0;
}