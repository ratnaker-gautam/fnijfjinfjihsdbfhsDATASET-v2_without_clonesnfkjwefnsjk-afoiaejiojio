//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1000
#define MAX_SUMMARY_LENGTH 200

int main() {
    // Get the text from the user.
    char text[MAX_TEXT_LENGTH];
    printf("Enter the text to be summarized: ");
    fgets(text, MAX_TEXT_LENGTH, stdin);

    // Remove all the punctuation from the text.
    int i;
    for (i = 0; i < strlen(text); i++) {
        if (text[i] == '.' || text[i] == ',' || text[i] == ';' || text[i] == ':' || text[i] == '!' || text[i] == '?') {
            text[i] = ' ';
        }
    }

    // Convert the text to lowercase.
    for (i = 0; i < strlen(text); i++) {
        text[i] = tolower(text[i]);
    }

    // Tokenize the text.
    char *tokens[MAX_TEXT_LENGTH];
    int numTokens = 0;
    char *token = strtok(text, " ");
    while (token != NULL) {
        tokens[numTokens++] = token;
        token = strtok(NULL, " ");
    }

    // Remove all the stop words from the tokens.
    char *stopWords[] = {"a", "an", "the", "and", "or", "but", "for", "nor", "yet", "so", "as", "at", "by", "from", "in", "into", "of", "on", "to", "with", "he", "she", "it", "they", "we", "you", "I", "me", "my", "mine", "his", "her", "hers", "its", "their", "theirs", "our", "ours", "your", "yours", "mine"};
    int numStopWords = sizeof(stopWords) / sizeof(char *);
    for (i = 0; i < numTokens; i++) {
        int isStopWord = 0;
        for (int j = 0; j < numStopWords; j++) {
            if (strcmp(tokens[i], stopWords[j]) == 0) {
                isStopWord = 1;
                break;
            }
        }
        if (isStopWord) {
            tokens[i] = NULL;
        }
    }

    // Count the frequency of each token.
    int frequencies[MAX_TEXT_LENGTH];
    for (i = 0; i < MAX_TEXT_LENGTH; i++) {
        frequencies[i] = 0;
    }
    for (i = 0; i < numTokens; i++) {
        if (tokens[i] != NULL) {
            frequencies[i]++;
        }
    }

    // Sort the tokens by frequency.
    for (i = 0; i < numTokens; i++) {
        for (int j = i + 1; j < numTokens; j++) {
            if (frequencies[i] < frequencies[j]) {
                char *temp = tokens[i];
                tokens[i] = tokens[j];
                tokens[j] = temp;
                int tempFreq = frequencies[i];
                frequencies[i] = frequencies[j];
                frequencies[j] = tempFreq;
            }
        }
    }

    // Get the top 10 tokens.
    char *topTokens[10];
    for (i = 0; i < 10; i++) {
        topTokens[i] = tokens[i];
    }

    // Generate the summary.
    char summary[MAX_SUMMARY_LENGTH];
    int summaryLength = 0;
    for (i = 0; i < 10; i++) {
        if (topTokens[i] != NULL) {
            strcat(summary, topTokens[i]);
            strcat(summary, " ");
            summaryLength++;
        }
    }

    // Print the summary.
    printf("The summary is: %s\n", summary);

    return 0;
}