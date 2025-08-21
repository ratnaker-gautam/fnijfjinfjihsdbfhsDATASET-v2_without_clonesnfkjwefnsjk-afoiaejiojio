//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX_WORDS 100
#define WORD_LENGTH 50
struct word {
    char word[WORD_LENGTH];
    int sentiment;
};
struct word positive_words[MAX_WORDS] = {{"good", 1}, {"great", 1}, {"happy", 1}, {"love", 1}, {"nice", 1}, {"positive", 1}, {"satisfied", 1}, {"terrific", 1}, {"wonderful", 1}};
struct word negative_words[MAX_WORDS] = {{"bad", -1}, {"disgusting", -1}, {"hate", -1}, {"horrible", -1}, {"miserable", -1}, {"negative", -1}, {"sad", -1}, {"terrible", -1}, {"unhappy", -1}};
int analyze_sentiment(char *text) {
    int total_sentiment = 0;
    char words[100][WORD_LENGTH];
    int num_words = 0;
    char *token = strtok(text, " .,!?");
    while (token != NULL) {
        int i;
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcasecmp(positive_words[i].word, token) == 0) {
                total_sentiment += positive_words[i].sentiment;
                break;
            }
            if (strcasecmp(negative_words[i].word, token) == 0) {
                total_sentiment += negative_words[i].sentiment;
                break;
            }
        }
        if (i >= MAX_WORDS && num_words < 99) {
            strcpy(words[num_words++], token);
        }
        token = strtok(NULL, " .,!?");
    }
    printf("Unrecognized words: ");
    for (int i = 0; i < num_words; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");
    return total_sentiment;
}
int main() {
    char text[100];
    printf("Enter text to analyze: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';
    int sentiment = analyze_sentiment(text);
    printf("Sentiment score: %d\n", sentiment);
    return 0;
}