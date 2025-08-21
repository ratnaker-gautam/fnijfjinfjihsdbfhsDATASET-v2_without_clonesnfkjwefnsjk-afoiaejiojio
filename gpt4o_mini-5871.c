//GPT-4o-mini DATASET v1.0 Category: Spam Detection System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 1024
#define MAX_SPAM_KEYWORDS 20
#define MAX_LINKS 10

// Function prototypes
void toLowercase(char *str);
int checkSpamKeywords(const char *input, const char *keywords[], int numKeywords);
int checkLinks(const char *input);
void displayReport(int spamKeywordCount, int linkCount);
void initializeSpamKeywords(const char *keywords[], int *numKeywords);

int main() {
    char input[MAX_INPUT_LENGTH];
    const char *spamKeywords[MAX_SPAM_KEYWORDS];
    int numKeywords = 0;

    initializeSpamKeywords(spamKeywords, &numKeywords);

    printf("Enter text to check for spam (type 'exit' to quit):\n");
    while (1) {
        printf("> ");
        fgets(input, MAX_INPUT_LENGTH, stdin);
        // Remove newline character from the input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break;
        }

        toLowercase(input);

        int spamKeywordCount = checkSpamKeywords(input, spamKeywords, numKeywords);
        int linkCount = checkLinks(input);

        displayReport(spamKeywordCount, linkCount);
    }

    return 0;
}

void toLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int checkSpamKeywords(const char *input, const char *keywords[], int numKeywords) {
    int count = 0;
    for (int i = 0; i < numKeywords; i++) {
        if (strstr(input, keywords[i]) != NULL) {
            count++;
        }
    }
    return count;
}

int checkLinks(const char *input) {
    int linkCount = 0;
    const char *p = input;
    while ((p = strstr(p, "http://")) != NULL || (p = strstr(p, "https://")) != NULL) {
        linkCount++;
        p += 7; // move pointer past "http://"
        if (linkCount >= MAX_LINKS) {
            break;
        }
    }
    return linkCount;
}

void displayReport(int spamKeywordCount, int linkCount) {
    printf("Spam Detection Report:\n");
    printf("Number of spam keywords found: %d\n", spamKeywordCount);
    printf("Number of links detected: %d\n\n", linkCount);
}

void initializeSpamKeywords(const char *keywords[], int *numKeywords) {
    keywords[0] = "win";
    keywords[1] = "money";
    keywords[2] = "free";
    keywords[3] = "winner";
    keywords[4] = "cash";
    keywords[5] = "prize";
    keywords[6] = "guarantee";
    keywords[7] = "urgent";
    keywords[8] = "act now";
    keywords[9] = "limited time offer";
    keywords[10] = "exclusive deal";
    keywords[11] = "risk free";
    keywords[12] = "click here";
    keywords[13] = "broadcast";
    keywords[14] = "spam";
    keywords[15] = "satisfaction";
    keywords[16] = "bulk email";
    keywords[17] = "freeness";
    keywords[18] = "reminder";
    keywords[19] = "dear friend";

    *numKeywords = MAX_SPAM_KEYWORDS;
}