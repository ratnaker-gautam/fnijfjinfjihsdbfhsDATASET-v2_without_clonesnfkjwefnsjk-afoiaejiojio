//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCES 100
#define MAX_WORDS 200
#define MAX_WORD_LENGTH 20

typedef struct {
    char *word;
    int sentiment_value;
} WordSentiment;

WordSentiment sentiment_list[] = {
    {"joyful", 2},
    {"happy", 2},
    {"delighted", 2},
    {"sorrowful", -2},
    {"sad", -2},
    {"angry", -2},
    {"fearful", -1},
    {"discontent", -1},
    {"neutral", 0},
    {"content", 1},
    {"hopeful", 1},
};

int get_sentiment_value(char *word) {
    for (int i = 0; i < sizeof(sentiment_list) / sizeof(sentiment_list[0]); i++) {
        if (strcmp(sentiment_list[i].word, word) == 0) {
            return sentiment_list[i].sentiment_value;
        }
    }
    return 0; // Unknown word returns neutral sentiment
}

void analyze_sentence(char *sentence) {
    char *word;
    int total_sentiment = 0;
    int word_count = 0;

    word = strtok(sentence, " ");
    while (word != NULL) {
        int sentiment = get_sentiment_value(word);
        total_sentiment += sentiment;
        word_count++;
        word = strtok(NULL, " ");
    }

    if (word_count == 0) {
        printf("Alas, no words were found in this sentence.\n");
        return;
    }

    float average_sentiment = (float)total_sentiment / word_count;

    printf("The sentiment of thine sentence is: ");
    if (average_sentiment > 0) {
        printf("Joyful and positive! 🌞 (Score: %.2f)\n", average_sentiment);
    } else if (average_sentiment < 0) {
        printf("Sorrowful and negative. 🌧️ (Score: %.2f)\n", average_sentiment);
    } else {
        printf("Neutral. 🌫️ (Score: %.2f)\n", average_sentiment);
    }
}

int main() {
    char sentences[MAX_SENTENCES][MAX_WORDS];
    int sentence_count = 0;

    printf("Hark! Welcome to the Medieval Sentiment Analysis Tool!\n");
    printf("Please scribe thy sentences (type 'exit' to finish):\n");

    while (sentence_count < MAX_SENTENCES) {
        printf("Enter sentence %d: ", sentence_count + 1);
        fgets(sentences[sentence_count], MAX_WORDS, stdin);
        sentences[sentence_count][strcspn(sentences[sentence_count], "\n")] = 0; // Remove newline

        if (strcmp(sentences[sentence_count], "exit") == 0) {
            break;
        }

        analyze_sentence(sentences[sentence_count]);
        sentence_count++;
    }

    printf("Farewell! You have contributed %d sentences to our noble cause.\n", sentence_count);
    return 0;
}