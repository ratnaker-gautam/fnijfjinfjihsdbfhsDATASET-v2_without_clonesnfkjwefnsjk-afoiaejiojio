//Falcon2-11B DATASET v1.0 Category: Text Summarizer ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to calculate the word frequency
int wordFrequency(char* sentence, int maxWords, int* wordCount) {
    int count = 0;
    int i = 0;
    while (sentence[i]!= '\0') {
        if (isalpha(sentence[i])) {
            count++;
            if (count > maxWords) {
                break;
            }
        }
        i++;
    }
    *wordCount = count;
    return count;
}

// Function to calculate the sentence score
int sentenceScore(char* sentence, int wordCount) {
    int i = 0;
    int score = 0;
    while (sentence[i]!= '\0') {
        score += (sentence[i] - 'A') + 1;
        i++;
    }
    score = score / wordCount;
    return score;
}

// Function to calculate the average score of sentences
int averageSentenceScore(char* sentences[], int numSentences) {
    int totalScore = 0;
    int totalWords = 0;
    int i = 0;
    while (i < numSentences) {
        int wordCount = wordFrequency(sentences[i], 100, &totalWords);
        totalScore += sentenceScore(sentences[i], wordCount);
        i++;
    }
    return totalScore / totalWords;
}

// Function to summarize the text
char* summarizeText(char* text, int numSentences) {
    char* summary = (char*)malloc(sizeof(char) * (strlen(text) + 1));
    int numWords = 0;
    int i = 0;
    int j = 0;
    int k = 0;
    while (i < numSentences) {
        int wordCount = wordFrequency(text, numWords, &numWords);
        int score = sentenceScore(text, wordCount);
        summary[j] = '\0';
        j++;
        if (score < averageSentenceScore(text, numSentences)) {
            k++;
        }
        i++;
    }
    while (k < numSentences) {
        summary[j] = '\0';
        j++;
        k++;
    }
    return summary;
}

int main() {
    char text[] = "This is a sample text. It contains some sentences. These sentences have different scores. The higher the score, the more important the sentence is.";
    char* sentences[100] = {
        "Sentence 1",
        "Sentence 2",
        "Sentence 3",
        "Sentence 4",
        "Sentence 5",
        "Sentence 6",
        "Sentence 7",
        "Sentence 8",
        "Sentence 9",
        "Sentence 10",
        "Sentence 11",
        "Sentence 12",
        "Sentence 13",
        "Sentence 14",
        "Sentence 15",
        "Sentence 16",
        "Sentence 17",
        "Sentence 18",
        "Sentence 19",
        "Sentence 20"
    };
    int numSentences = 20;
    char* summary = summarizeText(text, numSentences);
    printf("Summary:\n%s\n", summary);
    return 0;
}