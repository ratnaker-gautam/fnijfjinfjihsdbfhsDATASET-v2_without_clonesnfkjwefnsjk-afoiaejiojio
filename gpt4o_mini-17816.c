//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define POSITIVE_KEYWORDS 5
#define NEGATIVE_KEYWORDS 5

const char *positive_words[POSITIVE_KEYWORDS] = {"happy", "good", "great", "wonderful", "excellent"};
const char *negative_words[NEGATIVE_KEYWORDS] = {"sad", "bad", "terrible", "awful", "horrible"};

void analyze_sentiment(FILE *file) {
    char line[MAX_LINE_LENGTH];
    int positive_count = 0, negative_count = 0;
    
    while (fgets(line, sizeof(line), file)) {
        char *word = strtok(line, " \n");
        
        while (word != NULL) {
            for (int i = 0; i < POSITIVE_KEYWORDS; i++) {
                if (strcmp(word, positive_words[i]) == 0) {
                    positive_count++;
                }
            }
            for (int j = 0; j < NEGATIVE_KEYWORDS; j++) {
                if (strcmp(word, negative_words[j]) == 0) {
                    negative_count++;
                }
            }
            word = strtok(NULL, " \n");
        }
    }

    int sentiment_score = positive_count - negative_count;
    printf("Positive Words: %d\n", positive_count);
    printf("Negative Words: %d\n", negative_count);
    printf("Sentiment Score: %d\n", sentiment_score);

    if (sentiment_score > 0) {
        printf("Overall Sentiment: Positive\n");
    } else if (sentiment_score < 0) {
        printf("Overall Sentiment: Negative\n");
    } else {
        printf("Overall Sentiment: Neutral\n");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    analyze_sentiment(file);
    
    fclose(file);
    return EXIT_SUCCESS;
}