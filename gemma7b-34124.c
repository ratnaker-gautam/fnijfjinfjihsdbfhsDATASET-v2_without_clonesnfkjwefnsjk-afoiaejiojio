//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: satisfied
#include <stdio.h>
#include <string.h>

#define MAX_Sentiment_ANALYSIS_WORDS 50

char sentiment_analysis_words[MAX_Sentiment_ANALYSIS_WORDS][20] = {
    "Happy",
    "Joy",
    "Cheer",
    "Elated",
    "Exhilarated",
    "Content",
    "Satisfied",
    "Serene",
    "Peaceful",
    "Tranquil",
    "Nostalgic",
    "Nostalgic",
    "Nostalgic",
    "Apathetic",
    "Neutral",
    "Uninterested",
    "Indifferent",
    "Disgusted",
    "Angry",
    "Sad",
    "Frustrated",
    "Despondent",
    "Despisable",
    "Loathing",
    "Hatred",
    "Vile",
    "Hateful",
    "Despised",
    "Loathed"
};

int sentiment_analysis(char *text) {
    int i, sentiment_score = 0;
    for (i = 0; i < MAX_Sentiment_ANALYSIS_WORDS; i++) {
        if (strstr(text, sentiment_analysis_words[i])) {
            sentiment_score++;
        }
    }
    return sentiment_score;
}

int main() {
    char text[] = "I am satisfied with this program.";
    int sentiment_score = sentiment_analysis(text);
    printf("Sentiment score: %d\n", sentiment_score);

    return 0;
}