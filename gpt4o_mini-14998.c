//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The world has fallen, nature reclaims its dominion. 
In the ashes of a forgotten society, one can only analyze the remnants of human emotions. 
This tool scrapes the debris of their words in search of sentiment. */

#define MAX_LINES 100
#define MAX_LENGTH 256

// Function to analyze sentiment based on keywords
int analyze_sentiment(const char *line) {
    char *positive_words[] = {"love", "happy", "joy", "wonderful", "hope", "survival", "rebuild", "strength", "future", "light"};
    char *negative_words[] = {"hate", "sad", "terrible", "dark", "fear", "despair", "lost", "death", "ruin", "end"};

    int score = 0;
    
    // Count positive words
    for (int i = 0; i < sizeof(positive_words) / sizeof(positive_words[0]); i++) {
        if (strstr(line, positive_words[i])) {
            score++;
        }
    }
    
    // Count negative words
    for (int i = 0; i < sizeof(negative_words) / sizeof(negative_words[0]); i++) {
        if (strstr(line, negative_words[i])) {
            score--;
        }
    }
    
    return score;
}

// Function to categorize the overall sentiment
const char* categorize_sentiment(int score) {
    if (score > 0) return "Positive";
    if (score < 0) return "Negative";
    return "Neutral";
}

// Function to read lines from a file and analyze the sentiment for each
void analyze_sentiment_from_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("The file is lost amidst the ruins of civilization. Cannot proceed.\n");
        exit(1);
    }
    
    char line[MAX_LENGTH];
    int line_count = 0;
    int total_score = 0;
    
    while (fgets(line, sizeof(line), file) && line_count < MAX_LINES) {
        line_count++;
        int score = analyze_sentiment(line);
        total_score += score;
        printf("Line %d: '%s' [Score: %d]- ", line_count, line, score);
        printf("Sentiment: %s\n", categorize_sentiment(score));
    }
    
    fclose(file);
    
    printf("\nOverall Sentiment Analysis: Total Score = %d\n", total_score);
    printf("Average Sentiment: %s\n", categorize_sentiment(total_score / line_count));
}

// Main function where everything begins
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("In this desolate world, please provide a file containing echoes of humanity's thoughts.\n");
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    printf("Awakening the echoes of the past...\n");
    analyze_sentiment_from_file(argv[1]);

    printf("The analysis is complete. Wisdom gleaned from the ruins.\n");
    return 0;
}