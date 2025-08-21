//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTENCES 100
#define MAX_LENGTH 256
#define KEYWORD_COUNT 5

typedef struct {
    char sentences[MAX_SENTENCES][MAX_LENGTH];
    int count;
} Summary;

void initializeSummary(Summary* summary) {
    summary->count = 0;
}

int isKeywordPresent(const char* sentence, const char* keywords[]) {
    for (int i = 0; i < KEYWORD_COUNT; i++) {
        if (strstr(sentence, keywords[i]) != NULL) {
            return 1; // Keyword found
        }
    }
    return 0; // No keyword found
}

void addSentence(Summary* summary, const char* sentence) {
    if (summary->count < MAX_SENTENCES) {
        strncpy(summary->sentences[summary->count], sentence, MAX_LENGTH - 1);
        summary->sentences[summary->count][MAX_LENGTH - 1] = '\0'; // Null-terminate
        summary->count++;
    }
}

void processTextFile(const char* filename, const char* keywords[], Summary* summary) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        return;
    }

    char line[MAX_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        // Split lines into sentences based on '.', '!', '?'
        char* sentence = strtok(line, ".!?");
        while (sentence != NULL) {
            // Trim whitespaces and check for keywords
            char* trim = sentence + strspn(sentence, " \t\n"); // Trim left
            if (isKeywordPresent(trim, keywords)) {
                addSentence(summary, trim);
            }
            sentence = strtok(NULL, ".!?");
        }
    }

    fclose(file);
}

void printSummary(const Summary* summary) {
    printf("Summary:\n");
    for (int i = 0; i < summary->count; i++) {
        printf("%s.\n", summary->sentences[i]);
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <text_file>\n", argv[0]);
        return 1;
    }

    const char* keywords[KEYWORD_COUNT] = {
        "important", "critical", "noteworthy", "essential", "significant"
    };

    Summary summary;
    initializeSummary(&summary);

    processTextFile(argv[1], keywords, &summary);
    printSummary(&summary);

    return 0;
}