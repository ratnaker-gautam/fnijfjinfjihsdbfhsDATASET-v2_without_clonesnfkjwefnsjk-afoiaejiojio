//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SENTENCE_LENGTH 100
#define MAX_NUM_SENTENCES 1000
#define MAX_WORD_LENGTH 20

// Function to split a sentence into words
void split_sentence(char* sentence, char** words) {
    int num_words = 0;
    char* word = strtok(sentence, " ");
    while (word!= NULL) {
        if (num_words >= MAX_NUM_SENTENCES) {
            break;
        }
        words[num_words] = malloc(MAX_WORD_LENGTH * sizeof(char));
        strcpy(words[num_words], word);
        num_words++;
        word = strtok(NULL, " ");
    }
}

// Function to calculate the sentiment score of a sentence
int calculate_sentiment_score(char* sentence) {
    int score = 0;
    char* word = strtok(sentence, " ");
    while (word!= NULL) {
        if (strcmp(word, "happy") == 0) {
            score += 1;
        } else if (strcmp(word, "sad") == 0) {
            score -= 1;
        }
        word = strtok(NULL, " ");
    }
    return score;
}

// Function to analyze the sentiment of a text file
void analyze_sentiment(FILE* file) {
    char sentence[MAX_SENTENCE_LENGTH];
    char* words[MAX_NUM_SENTENCES];
    int num_sentences = 0;
    int total_score = 0;

    while (fgets(sentence, MAX_SENTENCE_LENGTH, file)!= NULL) {
        split_sentence(sentence, words);
        int sentence_score = calculate_sentiment_score(sentence);
        total_score += sentence_score;
        num_sentences++;
    }

    double avg_score = (double) total_score / num_sentences;
    printf("Average sentiment score: %.2f\n", avg_score);
}

int main(int argc, char** argv) {
    if (argc!= 2) {
        printf("Usage:./sentiment_analysis <filename>\n");
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    analyze_sentiment(file);

    fclose(file);
    return 0;
}