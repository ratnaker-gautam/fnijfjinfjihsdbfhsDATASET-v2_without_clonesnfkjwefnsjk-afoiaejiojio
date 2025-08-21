//Gemma-7B DATASET v1.0 Category: Text Summarizer ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 512

typedef struct TextSummary {
    char **summary;
    int size;
} TextSummary;

TextSummary* summarizeText(char *text, int textLength) {
    TextSummary *summary = malloc(sizeof(TextSummary));
    summary->summary = malloc(MAX_BUFFER_SIZE);
    summary->size = 0;

    char **keywords = malloc(MAX_BUFFER_SIZE);
    int numKeywords = 0;

    // Keyword extraction
    for (int i = 0; i < textLength; i++) {
        char word[MAX_BUFFER_SIZE];
        word[0] = text[i];
        word[1] = '\0';

        if (!strcmp(word, " ") || !strcmp(word, ",")) {
            if (numKeywords > 0) {
                keywords[numKeywords++] = malloc(MAX_BUFFER_SIZE);
                strcpy(keywords[numKeywords - 1], word);
            } else {
                keywords[numKeywords++] = malloc(MAX_BUFFER_SIZE);
                strcpy(keywords[numKeywords - 1], word);
            }
        }
    }

    // Text summarization
    for (int i = 0; i < numKeywords; i++) {
        char summarySentence[MAX_BUFFER_SIZE];
        sprintf(summarySentence, "The keyword '%s' appears in the text.", keywords[i]);
        summary->summary[summary->size++] = summarySentence;
    }

    free(keywords);

    return summary;
}

int main() {
    char text[] = "This is a sample text. It has many keywords, such as 'apple', 'banana', and 'orange'.";
    int textLength = strlen(text);

    TextSummary *summary = summarizeText(text, textLength);

    for (int i = 0; i < summary->size; i++) {
        printf("%s\n", summary->summary[i]);
    }

    free(summary);

    return 0;
}