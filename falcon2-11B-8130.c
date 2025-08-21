//Falcon2-11B DATASET v1.0 Category: Sentiment analysis tool ; Style: energetic
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

int main() {
    // Prompt user for input
    printf("Enter a sentence to analyze: ");
    char sentence[100];
    fgets(sentence, sizeof(sentence), stdin);

    // Tokenize the sentence into individual words
    char *words[100];
    int num_words = 0;
    char *word = strtok(sentence, " \n");
    while (word!= NULL) {
        words[num_words++] = word;
        word = strtok(NULL, " \n");
    }

    // Calculate sentiment score for each word
    int sentiment_score[num_words];
    int i;
    for (i = 0; i < num_words; i++) {
        sentiment_score[i] = 0;
        int pos_words = 0;
        int neg_words = 0;
        int num_words = 0;
        for (int j = 0; j < i; j++) {
            if (strcmp(words[j], words[i]) == 0) {
                if (strcmp(words[j], "good") == 0 ||
                    strcmp(words[j], "great") == 0 ||
                    strcmp(words[j], "best") == 0 ||
                    strcmp(words[j], "excellent") == 0 ||
                    strcmp(words[j], "happy") == 0 ||
                    strcmp(words[j], "joy") == 0 ||
                    strcmp(words[j], "delighted") == 0 ||
                    strcmp(words[j], "pleased") == 0 ||
                    strcmp(words[j], "pleasure") == 0 ||
                    strcmp(words[j], "amazing") == 0) {
                    pos_words++;
                } else if (strcmp(words[j], "bad") == 0 ||
                            strcmp(words[j], "terrible") == 0 ||
                            strcmp(words[j], "horrible") == 0 ||
                            strcmp(words[j], "awful") == 0 ||
                            strcmp(words[j], "sad") == 0 ||
                            strcmp(words[j], "unhappy") == 0 ||
                            strcmp(words[j], "depressed") == 0 ||
                            strcmp(words[j], "disappointed") == 0 ||
                            strcmp(words[j], "displeasure") == 0 ||
                            strcmp(words[j], "disgust") == 0 ||
                            strcmp(words[j], "disgrace") == 0) {
                    neg_words++;
                } else {
                    num_words++;
                }
            }
        }
        if (pos_words > neg_words) {
            sentiment_score[i] = 1;
        } else if (pos_words < neg_words) {
            sentiment_score[i] = -1;
        } else {
            sentiment_score[i] = 0;
        }
    }

    // Calculate average sentiment score
    float avg_score = 0.0;
    for (i = 0; i < num_words; i++) {
        avg_score += sentiment_score[i];
    }
    avg_score /= num_words;

    // Output sentiment score
    printf("Sentiment score: %.2f\n", avg_score);

    return 0;
}