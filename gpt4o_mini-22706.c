//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 256
#define MAX_KEYWORDS 10

typedef struct {
    char *word;
    int sentiment; // 1 for positive, -1 for negative, 0 for neutral
} Keyword;

Keyword keywords[MAX_KEYWORDS] = {
    {"happy", 1},
    {"joy", 1},
    {"good", 1},
    {"love", 1},
    {"great", 1},
    {"sad", -1},
    {"hate", -1},
    {"bad", -1},
    {"angry", -1},
    {"hate", -1},
};

void analyze_sentiment(const char *line) {
    int score = 0;
    char *token = strtok(line, " ");
    
    while (token != NULL) {
        for (int i = 0; i < MAX_KEYWORDS; i++) {
            if (strcmp(token, keywords[i].word) == 0) {
                score += keywords[i].sentiment;
                break;
            }
        }
        token = strtok(NULL, " ");
    }

    if (score > 0) {
        printf("Positive Sentiment\n");
    } else if (score < 0) {
        printf("Negative Sentiment\n");
    } else {
        printf("Neutral Sentiment\n");
    }
}

int main() {
    char line[MAX_LINE_LENGTH];

    printf("Simple Sentiment Analysis Tool\n");
    printf("Enter sentences (type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(line, sizeof(line), stdin);

        // Remove trailing newline character
        line[strcspn(line, "\n")] = 0;

        if (strcmp(line, "exit") == 0) {
            break;
        }

        analyze_sentiment(line);
    }

    printf("Goodbye!\n");
    return 0;
}