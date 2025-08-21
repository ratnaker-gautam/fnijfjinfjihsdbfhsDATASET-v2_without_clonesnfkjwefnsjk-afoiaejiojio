//GPT-4o-mini DATASET v1.0 Category: Text Summarizer ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXTEXTLENGTH 1024
#define MAXSUMMARYLENGTH 256
#define MAXSENTENCES 100

typedef struct {
    char *text;
    int index;
} Sentence;

void extractSentences(char *text, Sentence *sentences, int *count) {
    char *token = strtok(text, ".!?");
    while (token != NULL && *count < MAXSENTENCES) {
        sentences[*count].text = token;
        sentences[*count].index = *count; 
        (*count)++;
        token = strtok(NULL, ".!?");
    }
}

void calculateSentenceScores(Sentence *sentences, int count, int *scores) {
    for (int i = 0; i < count; i++) {
        scores[i] = 0;
        char *word = strtok(sentences[i].text, " ");
        while (word != NULL) {
            if (strlen(word) > 5) { // simple scoring based on word length
                scores[i]++;
            }
            word = strtok(NULL, " ");
        }
    }
}

void summarizeText(Sentence *sentences, int count, char *summary) {
    int *scores = malloc(count * sizeof(int));
    calculateSentenceScores(sentences, count, scores);

    int summaryIndex = 0;
    for (int i = 0; i < count; i++) {
        if (scores[i] > 0) {
            if (summaryIndex + strlen(sentences[i].text) + 1 >= MAXSUMMARYLENGTH) {
                break;
            }
            strcat(summary, sentences[i].text);
            strcat(summary, ". ");
            summaryIndex += strlen(sentences[i].text) + 2; // Adding sentence length and period
        }
    }
    free(scores);
}

int main() {
    char inputText[MAXTEXTLENGTH] = 
        "In the neon-soaked streets, a shadow walks. All cyborg eyes look towards the horizon. "
        "Data streams hum with life, flickering like old tech. The city breathes, an urban legend drowned in wires. "
        "A hacker’s heart beats, tapping into the mainframe. Unseen, the pulse of the digital realm quickens.";
    
    printf("Input Text: \n%s\n\n", inputText);

    Sentence sentences[MAXSENTENCES];
    int sentenceCount = 0;
    extractSentences(inputText, sentences, &sentenceCount);

    char summary[MAXSUMMARYLENGTH] = "";
    summarizeText(sentences, sentenceCount, summary);

    printf("Summary: \n%s\n", summary);

    return 0;
}