//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 10000
#define WORD_LENGTH 50
#define LINE_LENGTH 1024
#define DICTIONARY_SIZE 500
#define ALPHABET_SIZE 26
#define WORD_PROBABILITY_THRESHOLD 0.01

typedef struct {
    char word[WORD_LENGTH];
    int positive_count;
    int negative_count;
} Word;

Word dictionary[DICTIONARY_SIZE];
float positive_probability, negative_probability;
int num_words;

void preprocess(char *line) {
    char word[WORD_LENGTH];
    char *token = strtok(line, " ,.-:;()[]{}<>\t\n\r");
    int len = 0;

    while (token != NULL) {
        for (int i = 0; i < strlen(token); i++) {
            token[i] = tolower(token[i]);
        }

        strncpy(word, token, WORD_LENGTH);
        word[strlen(token)] = '\0';

        int index = 0;
        for (int j = 0; j < num_words; j++) {
            if (strcmp(word, dictionary[j].word) == 0) {
                index = j;
                break;
            }
        }

        if (index == num_words) {
            strcpy(dictionary[num_words].word, word);
            num_words++;
        }

        token = strtok(NULL, " ,.-:;()[]{}<>\t\n\r");
    }
}

void train() {
    FILE *file = fopen("training.txt", "r");
    char line[LINE_LENGTH];
    int num_lines = 0;

    if (file == NULL) {
        printf("Error: Unable to open the training file.\n");
        exit(1);
    }

    while (fgets(line, LINE_LENGTH, file) != NULL) {
        preprocess(line);
        num_lines++;
    }

    fclose(file);

    for (int i = 0; i < num_words; i++) {
        if (strstr(dictionary[i].word, "positive") != NULL) {
            dictionary[i].positive_count++;
            positive_probability += log((float)dictionary[i].positive_count / num_lines);
        } else {
            dictionary[i].negative_count++;
            negative_probability += log((float)dictionary[i].negative_count / num_lines);
        }
    }

    positive_probability = exp(positive_probability);
    negative_probability = exp(negative_probability);
}

int predict(char *line) {
    int num_positive_words = 0, num_negative_words = 0;
    preprocess(line);

    for (int i = 0; i < num_words; i++) {
        if (strstr(dictionary[i].word, "positive") != NULL) {
            num_positive_words++;
            float p_given_word = (float)dictionary[i].positive_count / (dictionary[i].positive_count + dictionary[i].negative_count);
            positive_probability *= pow(p_given_word, strlen(line) / (float)strlen(line) * log(2.0));
        } else {
            num_negative_words++;
            float n_given_word = (float)dictionary[i].negative_count / (dictionary[i].positive_count + dictionary[i].negative_count);
            negative_probability *= pow(n_given_word, strlen(line) / (float)strlen(line) * log(2.0));
        }
    }

    if (positive_probability > negative_probability) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    train();

    FILE *file = fopen("test.txt", "r");
    char line[LINE_LENGTH];

    if (file == NULL) {
        printf("Error: Unable to open the test file.\n");
        exit(1);
    }

    while (fgets(line, LINE_LENGTH, file) != NULL) {
        int sentiment = predict(line);
        if (sentiment == 1) {
            printf("%s: Positive\n", line);
        } else {
            printf("%s: Negative\n", line);
        }
    }

    fclose(file);
    return 0;
}