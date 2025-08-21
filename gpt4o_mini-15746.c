//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LENGTH 256
#define POSITIVE_WORDS 3
#define NEGATIVE_WORDS 3

char *positive_words[POSITIVE_WORDS] = {"happy", "good", "love"};
char *negative_words[NEGATIVE_WORDS] = {"sad", "bad", "hate"};

void analyze_sentiment(char *line, int *positive_count, int *negative_count) {
    char *token = strtok(line, " \n");
    
    while (token != NULL) {
        for (int i = 0; i < POSITIVE_WORDS; i++) {
            if (strcmp(token, positive_words[i]) == 0) {
                (*positive_count)++;
                break;
            }
        }
        
        for (int j = 0; j < NEGATIVE_WORDS; j++) {
            if (strcmp(token, negative_words[j]) == 0) {
                (*negative_count)++;
                break;
            }
        }
        
        token = strtok(NULL, " \n");
    }
}

void print_sentiment(int positive_count, int negative_count) {
    printf("Analysis Complete:\n");
    printf("Positive words count: %d\n", positive_count);
    printf("Negative words count: %d\n", negative_count);
    
    if (positive_count > negative_count) {
        printf("Overall Sentiment: Positive\n");
    } else if (negative_count > positive_count) {
        printf("Overall Sentiment: Negative\n");
    } else {
        printf("Overall Sentiment: Neutral\n");
    }
}

int main() {
    FILE *file;
    char *filename = "input.txt";
    char line[MAX_LENGTH];
    int positive_count = 0, negative_count = 0;
    
    file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }
    
    while (fgets(line, sizeof(line), file)) {
        analyze_sentiment(line, &positive_count, &negative_count);
    }
    
    fclose(file);
    
    print_sentiment(positive_count, negative_count);
    
    return EXIT_SUCCESS;
}