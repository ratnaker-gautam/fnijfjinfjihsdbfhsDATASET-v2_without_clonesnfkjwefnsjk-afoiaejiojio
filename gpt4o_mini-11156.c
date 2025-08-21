//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LENGTH 256

typedef struct {
    char *keyword;
    int sentiment;
} SentimentWord;

SentimentWord sentimentWords[] = {
    {"love", 1},
    {"great", 1},
    {"amazing", 1},
    {"happy", 1},
    {"good", 1},
    {"hate", -1},
    {"terrible", -1},
    {"bad", -1},
    {"sad", -1},
    {"awful", -1}
};

int numSentimentWords = sizeof(sentimentWords) / sizeof(SentimentWord);

void initializeSurvivorBase() {
    printf("[*] Initializing survivor base...\n");
    printf("[*] Checking supplies...\n");
    printf("[*] Scanning for hostile entities...\n");
    printf("[*] Survivors ready for analysis.\n");
}

int analyzeSentiment(char *line) {
    int totalSentiment = 0;
    char *token = strtok(line, " ");
    
    while (token != NULL) {
        for (int i = 0; i < numSentimentWords; i++) {
            if (strcasecmp(token, sentimentWords[i].keyword) == 0) {
                totalSentiment += sentimentWords[i].sentiment;
                break;
            }
        }
        token = strtok(NULL, " ");
    }
    
    return totalSentiment;
}

void reportAnalysis(int sentimentScore) {
    if (sentimentScore > 0) {
        printf("[+] Overall sentiment: Positive (%d points)\n", sentimentScore);
    } else if (sentimentScore < 0) {
        printf("[-] Overall sentiment: Negative (%d points)\n", sentimentScore);
    } else {
        printf("[*] Overall sentiment: Neutral (0 points)\n");
    }
}

void gatherSurvivorReports() {
    FILE *file = fopen("survivor_reports.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "[!] Error: Could not open survivor_reports.txt\n");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LENGTH];
    int lineNumber = 0;
    
    while (fgets(line, sizeof(line), file)) {
        lineNumber++;
        printf("[*] Analyzing line %d...\n", lineNumber);
        line[strcspn(line, "\n")] = 0; // Remove newline character
        
        int sentimentScore = analyzeSentiment(line);
        reportAnalysis(sentimentScore);
    }
    
    fclose(file);
    printf("[*] Finished analyzing reports.\n");
}

int main() {
    initializeSurvivorBase();
    gatherSurvivorReports();
    
    return 0;
}