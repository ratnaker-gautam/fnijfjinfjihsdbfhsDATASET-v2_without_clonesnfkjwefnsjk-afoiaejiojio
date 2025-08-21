//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TEXT_LENGTH 10000
#define MAX_SENTENCES 100
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 100

// Structure to hold a sentence and its score
typedef struct {
    char sentence[MAX_TEXT_LENGTH];
    int score;
} Sentence;

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to tokenize text into sentences
int tokenizeSentences(const char *text, Sentence *sentences) {
    char *textCopy = strdup(text);
    char *token = strtok(textCopy, ".!?");
    int count = 0;

    while (token != NULL) {
        // Remove leading and trailing whitespace
        while (isspace(*token)) token++;
        if (*token) {
            strncpy(sentences[count].sentence, token, MAX_TEXT_LENGTH);
            sentences[count].score = 0; // Initialize score
            count++;
        }
        token = strtok(NULL, ".!?");
    }
    free(textCopy);
    return count;
}

// Function to calculate word frequency
void calculateWordFrequency(const char *text, int *wordFrequency) {
    char *textCopy = strdup(text);
    char *token = strtok(textCopy, " ,.-;:\n\t");
    int totalWords = 0;

    while (token != NULL) {
        toLowerCase(token);
        wordFrequency[totalWords++] = strdup(token);
        token = strtok(NULL, " ,.-;:\n\t");
    }
    free(textCopy);
}

// Function to summarize text by selecting top sentences
void summarizeText(Sentence *sentences, int count, int numSentences) {
    for (int i = 0; i < count; i++) {
        for (int j = 0; j < count; j++) {
            int score = 0;
            // Simulating an arbitrary scoring system, counting unique words
            char *token = strtok(sentences[i].sentence, " ,.-;:\n\t");
            while (token != NULL) {
                score++;
                token = strtok(NULL, " ,.-;:\n\t");
            }
            sentences[i].score += score;
        }
    }

    // Sort sentences by score in descending order
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (sentences[j].score < sentences[j + 1].score) {
                Sentence temp = sentences[j];
                sentences[j] = sentences[j + 1];
                sentences[j + 1] = temp;
            }
        }
    }

    printf("Summary:\n");
    for (int i = 0; i < numSentences && i < count; i++) {
        printf("%s.\n", sentences[i].sentence);
    }
}

int main() {
    char text[MAX_TEXT_LENGTH];
    Sentence sentences[MAX_SENTENCES];
    int numSentences;

    printf("Enter the text (end with END):\n");
    char buffer[MAX_TEXT_LENGTH];
    while (1) {
        fgets(buffer, sizeof(buffer), stdin);
        if (strcmp(buffer, "END\n") == 0) break;
        strcat(text, buffer);
    }

    numSentences = tokenizeSentences(text, sentences);
    summarizeText(sentences, numSentences, 3);

    return 0;
}