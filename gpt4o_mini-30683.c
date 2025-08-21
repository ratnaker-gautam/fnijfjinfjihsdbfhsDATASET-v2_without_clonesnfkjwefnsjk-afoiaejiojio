//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define POSITIVE_WORDS 5
#define NEGATIVE_WORDS 5

// Function prototypes
void analyze_sentiment(FILE *file);
int get_sentiment_score(const char *line);
int is_positive_word(const char *word);
int is_negative_word(const char *word);
void to_lower_case(char *str);

const char *positive_words[POSITIVE_WORDS] = {"happy", "good", "great", "love", "awesome"};
const char *negative_words[NEGATIVE_WORDS] = {"sad", "bad", "terrible", "hate", "awful"};

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening the file");
        return 1;
    }

    analyze_sentiment(file);
    fclose(file);
    return 0;
}

void analyze_sentiment(FILE *file) {
    char line[MAX_LINE_LENGTH];
    int total_score = 0, line_count = 0;

    while (fgets(line, sizeof(line), file)) {
        to_lower_case(line);
        int score = get_sentiment_score(line);
        total_score += score;
        line_count++;
    }

    printf("Total Sentiment Score: %d\n", total_score);
    if (line_count > 0) {
        printf("Average Sentiment Score: %.2f\n", (float)total_score / line_count);
    }
}

int get_sentiment_score(const char *line) {
    int score = 0;
    char *word = strtok(line, " \n");

    while (word != NULL) {
        if (is_positive_word(word)) {
            score++;
        } else if (is_negative_word(word)) {
            score--;
        }
        word = strtok(NULL, " \n");
    }

    return score;
}

int is_positive_word(const char *word) {
    for (int i = 0; i < POSITIVE_WORDS; i++) {
        if (strcmp(word, positive_words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

int is_negative_word(const char *word) {
    for (int i = 0; i < NEGATIVE_WORDS; i++) {
        if (strcmp(word, negative_words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

void to_lower_case(char *str) {
    for (; *str; ++str) {
        *str = tolower(*str);
    }
}