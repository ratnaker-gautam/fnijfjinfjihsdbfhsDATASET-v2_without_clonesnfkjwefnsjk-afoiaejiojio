//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 100
#define MAX_LENGTH 256

typedef struct {
    char *positiveWords[MAX_LENGTH];
    char *negativeWords[MAX_LENGTH];
    int posCount;
    int negCount;
} SentimentDictionary;

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void loadSentimentWords(SentimentDictionary *dict) {
    // Load positive words
    dict->positiveWords[0] = "happy"; 
    dict->positiveWords[1] = "good"; 
    dict->positiveWords[2] = "excellent"; 
    dict->positiveWords[3] = "awesome"; 
    dict->positiveWords[4] = "fantastic"; 
    dict->posCount = 5;

    // Load negative words
    dict->negativeWords[0] = "sad"; 
    dict->negativeWords[1] = "bad"; 
    dict->negativeWords[2] = "terrible"; 
    dict->negativeWords[3] = "awful"; 
    dict->negativeWords[4] = "horrible"; 
    dict->negCount = 5;
}

int analyzeSentiment(const char *line, SentimentDictionary *dict) {
    int score = 0;
    char word[MAX_LENGTH];
    const char *delimiters = " ,.-!?\"\n";
    
    char *lineCopy = strdup(line);
    char *token = strtok(lineCopy, delimiters);
    
    while (token != NULL) {
        toLowerCase(token);

        for (int i = 0; i < dict->posCount; i++) {
            if (strcmp(token, dict->positiveWords[i]) == 0) {
                score++;
            }
        }

        for (int i = 0; i < dict->negCount; i++) {
            if (strcmp(token, dict->negativeWords[i]) == 0) {
                score--;
            }
        }

        token = strtok(NULL, delimiters);
    }

    free(lineCopy);
    return score;
}

void classifySentiment(int score) {
    if (score > 0) {
        printf("Sentiment: Positive 😊 (score: %d)\n", score);
    } else if (score < 0) {
        printf("Sentiment: Negative 😞 (score: %d)\n", score);
    } else {
        printf("Sentiment: Neutral 😐 (score: %d)\n", score);
    }
}

int main() {
    SentimentDictionary dict;
    loadSentimentWords(&dict);

    char *lines[MAX_LINES];
    char buffer[MAX_LENGTH];

    printf("Enter up to %d lines of text (type 'exit' to finish):\n", MAX_LINES);
    
    for (int i = 0; i < MAX_LINES; i++) {
        printf("Line %d: ", i + 1);
        fgets(buffer, sizeof(buffer), stdin);
        
        if (strncmp(buffer, "exit", 4) == 0) {
            break;
        }

        lines[i] = strdup(buffer);
    }

    printf("\nAnalyzing sentiment...\n\n");
    
    for (int i = 0; i < MAX_LINES; i++) {
        if (lines[i] == NULL) {
            continue;
        }
        
        int score = analyzeSentiment(lines[i], &dict);
        printf("Line %d: \"%s", i + 1, lines[i]);
        classifySentiment(score);
        
        free(lines[i]);
    }

    return 0;
}