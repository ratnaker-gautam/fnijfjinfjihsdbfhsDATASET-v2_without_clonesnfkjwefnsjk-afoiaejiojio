//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCES 100
#define MAX_LENGTH 256

// A struct to hold sentiment analysis results
typedef struct {
    char romanticSentence[MAX_LENGTH];
    int sentimentScore; // Positive, Negative, Neutral
} SentimentResult;

// Function to evaluate the romantic sentiment behind a sentence
int evaluateSentiment(const char *sentence) {
    // Defining arrays of romantic sentiment words
    const char *positiveWords[] = {"love", "passionate", "adore", "cherish", "heart", "endearing", "beloved", "romantic"};
    const char *negativeWords[] = {"hate", "sad", "pain", "lonely", "broken", "farewell"};

    int score = 0;

    for (int i = 0; i < sizeof(positiveWords) / sizeof(positiveWords[0]); i++) {
        if (strstr(sentence, positiveWords[i]) != NULL) {
            score++;
        }
    }

    for (int i = 0; i < sizeof(negativeWords) / sizeof(negativeWords[0]); i++) {
        if (strstr(sentence, negativeWords[i]) != NULL) {
            score--;
        }
    }

    return score > 0 ? 1 : (score < 0 ? -1 : 0);
}

// Function to analyze a collection of romantic sentences
void analyzeSentiments(char sentences[][MAX_LENGTH], SentimentResult results[], int count) {
    for (int i = 0; i < count; i++) {
        results[i].sentimentScore = evaluateSentiment(sentences[i]);
        strncpy(results[i].romanticSentence, sentences[i], MAX_LENGTH);
    }
}

// Function to display sentiment results in a romantic manner
void displayResults(SentimentResult results[], int count) {
    printf("🌹 Romantic Sentiment Analysis Results 🌹\n");
    printf("-----------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("Sentence: \"%s\"\n", results[i].romanticSentence);
        if (results[i].sentimentScore == 1) {
            printf("Sentiment: 💖 Positive\n");
        } else if (results[i].sentimentScore == -1) {
            printf("Sentiment: 💔 Negative\n");
        } else {
            printf("Sentiment: 😐 Neutral\n");
        }
        printf("-----------------------------------------\n");
    }
}

int main() {
    char sentences[MAX_SENTENCES][MAX_LENGTH];
    SentimentResult results[MAX_SENTENCES];

    int count = 0;

    printf("Welcome to the Romance Sentiment Analysis Tool!\n");
    printf("Please enter up to %d romantic sentences (type 'exit' to finish):\n", MAX_SENTENCES);

    while (count < MAX_SENTENCES) {
        printf("Please enter sentence %d: ", count + 1);
        fgets(sentences[count], MAX_LENGTH, stdin);
        sentences[count][strcspn(sentences[count], "\n")] = 0; // Remove the newline character

        if (strcmp(sentences[count], "exit") == 0) {
            break;
        }
        count++;
    }

    analyzeSentiments(sentences, results, count);
    displayResults(results, count);

    printf("Thank you for using the Romance Sentiment Analysis Tool! May your heart always know love!\n");

    return 0;
}