//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100
#define WORD_LENGTH 20

typedef struct {
    char word[WORD_LENGTH];
    int sentiment;
} Word;

Word positive_words[] = {
    {"happy", 1}, {"joyful", 1}, {"peaceful", 1}, {"content", 1}, {"love", 1},
    {"excited", 1}, {"amazing", 1}, {"wonderful", 1}, {"marvelous", 1}, {"delighted", 1},
    {"great", 1}, {"fantastic", 1}, {"beautiful", 1}, {"charming", 1}, {"pleasant", 1},
    {"calm", 1}, {"serene", 1}, {"tranquil", 1}, {"harmonious", 1}, {"grateful", 1},
    {"cheerful", 1}, {"blissful", 1}, {"glad", 1}, {"satisfied", 1}, {"proud", 1},
};

Word negative_words[] = {
    {"sad", -1}, {"miserable", -1}, {"angry", -1}, {"frustrated", -1}, {"depressed", -1},
    {"hate", -1}, {"anxious", -1}, {"worried", -1}, {"disgusting", -1}, {"terrible", -1},
    {"awful", -1}, {"horrible", -1}, {"pathetic", -1}, {"miserable", -1}, {"desperate", -1},
    {"disappointed", -1}, {"displeased", -1}, {"unhappy", -1}, {"pessimistic", -1}, {"resentful", -1},
    {"bitter", -1}, {"sorrowful", -1}, {"distressed", -1}, {"gloomy", -1}, {"heartbroken", -1},
};

int main() {
    char line[1024];
    int sentiment = 0;
    int num_words = 0;
    Word words[MAX_WORDS];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        num_words = 0;
        char *token = strtok(line, " ,.\t\n");
        while (token != NULL) {
            int i;
            for (i = 0; i < sizeof(positive_words) / sizeof(Word); i++) {
                if (strcasecmp(token, positive_words[i].word) == 0) {
                    sentiment += positive_words[i].sentiment;
                    num_words++;
                    break;
                }
            }

            if (i >= sizeof(positive_words) / sizeof(Word)) {
                for (i = 0; i < sizeof(negative_words) / sizeof(Word); i++) {
                    if (strcasecmp(token, negative_words[i].word) == 0) {
                        sentiment -= negative_words[i].sentiment;
                        num_words++;
                        break;
                    }
                }
            }

            if (num_words < MAX_WORDS) {
                strcpy(words[num_words].word, token);
            }

            token = strtok(NULL, " ,.\t\n");
        }

        printf("The sentence '%s' has a sentiment score of %d.\n", line, sentiment);
        sentiment = 0;
    }

    return 0;
}