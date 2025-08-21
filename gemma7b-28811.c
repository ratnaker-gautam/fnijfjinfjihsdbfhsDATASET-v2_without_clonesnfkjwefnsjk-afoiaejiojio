//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: satisfied
#include <stdio.h>
#include <string.h>

#define MAX_SENTIMENT_WORDS 100

char sentiment_words[MAX_SENTIMENT_WORDS][20] = {
    "happy",
    "sad",
    "angry",
    "joyful",
    "excited",
    "frustrated",
    "proud",
    "guilty",
    "ashamed",
    "optimistic",
    "pessimistic",
    "curious",
    "doubtful",
    "hopeful",
    "fearful",
    "grateful",
    "envious",
    "loving",
    "hateful",
    "bitter",
    "sweet",
    "sour",
    "tender",
    "cruel",
    "merciful",
    "admiring",
    "inspiring",
    "trusting",
    "disgusted",
    "jealous",
    "patriotic",
    "nostalgic",
    "reflective",
    "energetic",
    "compassionate",
    "curious",
    "open-minded",
    "Forgiven"
};

int sentiment_score(char *sentence) {
    int score = 0;
    char *word = strtok(sentence, " ");

    while (word) {
        for (int i = 0; i < MAX_SENTIMENT_WORDS; i++) {
            if (strcmp(word, sentiment_words[i]) == 0) {
                score++;
            }
        }
        word = strtok(NULL, " ");
    }

    return score;
}

int main() {
    char sentence[] = "I am happy and excited about this new project.";

    int sentiment_score_result = sentiment_score(sentence);

    printf("The sentiment score for the sentence: %s is %d", sentence, sentiment_score_result);

    return 0;
}