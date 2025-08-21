//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

// O Romeo, Romeo! Wherefore art thou Romeo?
typedef enum {
    NEUTRAL,
    POSITIVE,
    NEGATIVE
} sentiment;

// A rose by any other word would smell as sweet.
char* words[] = {
    "love", "joy", "happy", "great", "wonderful",
    "hate", "sad", "terrible", "awful", "bad"
};

// But soft! What light through yonder window breaks?
int sentiment_analysis(char* text) {
    int score = 0;

    // 'Tis but thy form that is my enemy;
    // Thou art thyself, though not a Montague.
    for (int i = 0; i < strlen(text); i++) {
        for (int j = 0; j < sizeof(words) / sizeof(char*); j++) {
            if (strstr(text, words[j]) != NULL) {
                if (j < 5) {
                    score += 1;
                } else {
                    score -= 1;
                }
                break;
            }
        }
    }

    return score;
}

// My bounty is as boundless as the sea,
// My love as deep; the more I give to thee,
// The more I have, for both are infinite.
int main() {
    char* text = "I love you more than words can say.";
    int sentiment_score = sentiment_analysis(text);

    if (sentiment_score == NEUTRAL) {
        printf("With love's light wings did I o'erperch these walls;");
    } else if (sentiment_score > NEUTRAL) {
        printf("O, she doth teach the torches to burn bright!");
    } else {
        printf("But wherefore art thou not Romeo?");
    }

    return 0;
}