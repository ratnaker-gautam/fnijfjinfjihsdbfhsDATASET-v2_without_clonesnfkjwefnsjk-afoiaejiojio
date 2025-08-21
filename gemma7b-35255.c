//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: inquisitive
#include <stdio.h>
#include <string.h>

int main() {
    char str[100];
    printf("Enter a sentence: ");
    fgets(str, 100, stdin);

    int sentiment = sentiment_analysis(str);

    if (sentiment == 0) {
        printf("The sentence is neutral.\n");
    } else if (sentiment == 1) {
        printf("The sentence is positive.\n");
    } else if (sentiment == -1) {
        printf("The sentence is negative.\n");
    }

    return 0;
}

int sentiment_analysis(char *str) {
    int count_positive = 0;
    int count_negative = 0;
    char *word = strtok(str, " ");

    while (word) {
        if (word_is_positive(word)) {
            count_positive++;
        } else if (word_is_negative(word)) {
            count_negative++;
        }

        word = strtok(NULL, " ");
    }

    if (count_positive > count_negative) {
        return 1;
    } else if (count_positive < count_negative) {
        return -1;
    } else {
        return 0;
    }
}

int word_is_positive(char *word) {
    char *positive_words[] = {"happy", "joy", "good", "excellent", "great"};

    for (int i = 0; i < 5; i++) {
        if (strcmp(word, positive_words[i]) == 0) {
            return 1;
        }
    }

    return 0;
}

int word_is_negative(char *word) {
    char *negative_words[] = {"sad", "angry", "bad", "terrible", "awful"};

    for (int i = 0; i < 5; i++) {
        if (strcmp(word, negative_words[i]) == 0) {
            return 1;
        }
    }

    return 0;
}