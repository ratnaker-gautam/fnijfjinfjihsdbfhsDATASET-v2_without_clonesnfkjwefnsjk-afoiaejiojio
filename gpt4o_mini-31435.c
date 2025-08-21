//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1000
#define MAX_SENTENCES 100
#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

// Structure to hold sentences
typedef struct {
    char sentences[MAX_SENTENCES][MAX_INPUT_SIZE];
    int count;
} SentenceList;

// Function to tokenize input text into sentences
void tokenizeSentences(const char *text, SentenceList *sentenceList) {
    char *textCopy = strdup(text);
    char *token = strtok(textCopy, ".!?");
    sentenceList->count = 0;

    while (token != NULL && sentenceList->count < MAX_SENTENCES) {
        strcpy(sentenceList->sentences[sentenceList->count], token);
        sentenceList->count++;
        token = strtok(NULL, ".!?");
    }
    free(textCopy);
}

// Function to count the number of words in a sentence
int countWords(const char *sentence) {
    int count = 0;
    const char *pos = sentence;
    while (*pos) {
        while (*pos == ' ') pos++;
        if (*pos) {
            count++;
            while (*pos && *pos != ' ') pos++;
        }
    }
    return count;
}

// Function to summarize the text
void summarizeText(SentenceList *sentenceList, int maxSentences) {
    int *scores = malloc(sentenceList->count * sizeof(int));
    memset(scores, 0, sentenceList->count * sizeof(int));

    for (int i = 0; i < sentenceList->count; i++) {
        scores[i] = countWords(sentenceList->sentences[i]);
    }

    // Simple selection sort to get the top scoring sentences
    for (int i = 0; i < sentenceList->count - 1; i++) {
        for (int j = i + 1; j < sentenceList->count; j++) {
            if (scores[i] < scores[j]) {
                // Swap scores
                int tempScore = scores[i];
                scores[i] = scores[j];
                scores[j] = tempScore;

                // Swap sentences
                char tempSentence[MAX_INPUT_SIZE];
                strcpy(tempSentence, sentenceList->sentences[i]);
                strcpy(sentenceList->sentences[i], sentenceList->sentences[j]);
                strcpy(sentenceList->sentences[j], tempSentence);
            }
        }
    }

    // Print the top sentences for the summary
    printf("Summary:\n");
    for (int i = 0; i < maxSentences && i < sentenceList->count; i++) {
        printf(" - %s.\n", sentenceList->sentences[i]);
    }

    free(scores);
}

int main() {
    char inputText[MAX_INPUT_SIZE];
    SentenceList sentenceList;

    printf("Enter the text to summarize (end with 'END'):\n");

    // Read multi-line input until user types "END"
    while (1) {
        fgets(inputText, sizeof(inputText), stdin);
        if (strcmp(inputText, "END\n") == 0) {
            break;
        }
        // Concatenate the input text into the sentence list
        tokenizeSentences(inputText, &sentenceList);
    }

    // Limit the number of sentences to be summarized
    int maxSentences = 3;
    summarizeText(&sentenceList, maxSentences);

    return 0;
}