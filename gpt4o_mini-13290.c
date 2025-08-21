//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEYWORDS 10
#define MAX_LINE_LENGTH 256

// Structure to hold spam keywords
typedef struct {
    char *keywords[MAX_KEYWORDS];
    int count;
} SpamKeywords;

// Function to initialize spam keywords
void init_keywords(SpamKeywords *spamKeywords) {
    spamKeywords->keywords[0] = "free";
    spamKeywords->keywords[1] = "winner";
    spamKeywords->keywords[2] = "click here";
    spamKeywords->keywords[3] = "guaranteed";
    spamKeywords->keywords[4] = "money back";
    spamKeywords->keywords[5] = "cash bonus";
    spamKeywords->keywords[6] = "risk-free";
    spamKeywords->keywords[7] = "act now";
    spamKeywords->keywords[8] = "urgent";
    spamKeywords->keywords[9] = "limited time offer";
    spamKeywords->count = MAX_KEYWORDS;
}

// Function to check for spam keywords in a line
void check_spam(const char *line, SpamKeywords *spamKeywords, int *spamCount) {
    for (int i = 0; i < spamKeywords->count; i++) {
        if (strstr(line, spamKeywords->keywords[i]) != NULL) {
            (*spamCount)++;
            printf("Spam keyword found: %s in line: %s", spamKeywords->keywords[i], line);
        }
    }
}

// Function to read input lines and analyze for spam
void analyze_lines(SpamKeywords *spamKeywords) {
    char line[MAX_LINE_LENGTH];
    int spamCount = 0;

    printf("Enter text (type 'exit' to finish):\n");
    while (1) {
        fgets(line, sizeof(line), stdin);
        if (strcmp(line, "exit\n") == 0) {
            break;
        }
        check_spam(line, spamKeywords, &spamCount);
    }

    printf("\nTotal number of spam keywords found: %d\n", spamCount);
}

int main() {
    SpamKeywords spamKeywords;
    init_keywords(&spamKeywords);
    analyze_lines(&spamKeywords);
    
    return 0;
}