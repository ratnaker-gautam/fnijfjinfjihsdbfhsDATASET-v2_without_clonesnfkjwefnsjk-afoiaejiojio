//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_LINE_LENGTH 256
#define POSITIVE_WORDS_COUNT 5
#define NEGATIVE_WORDS_COUNT 5

const char *positive_words[POSITIVE_WORDS_COUNT] = {"happy", "joy", "love", "excellent", "good"};
const char *negative_words[NEGATIVE_WORDS_COUNT] = {"sad", "hate", "bad", "terrible", "awful"};

typedef struct {
    char line[MAX_LINE_LENGTH];
    int sentiment_score;
} line_data_t;

void *analyze_sentiment(void *arg) {
    line_data_t *data = (line_data_t *)arg;
    data->sentiment_score = 0;

    for (int i = 0; i < POSITIVE_WORDS_COUNT; i++) {
        if (strstr(data->line, positive_words[i]) != NULL) {
            data->sentiment_score++;
        }
    }

    for (int i = 0; i < NEGATIVE_WORDS_COUNT; i++) {
        if (strstr(data->line, negative_words[i]) != NULL) {
            data->sentiment_score--;
        }
    }

    pthread_exit(NULL);
}

void print_sentiment_result(const line_data_t *data) {
    if (data->sentiment_score > 0) {
        printf("Positive sentiment: %s (Score: %d)\n", data->line, data->sentiment_score);
    } else if (data->sentiment_score < 0) {
        printf("Negative sentiment: %s (Score: %d)\n", data->line, data->sentiment_score);
    } else {
        printf("Neutral sentiment: %s (Score: %d)\n", data->line, data->sentiment_score);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    pthread_t threads[MAX_LINE_LENGTH];
    line_data_t line_data[MAX_LINE_LENGTH];
    int thread_count = 0;

    while (fgets(line_data[thread_count].line, sizeof(line_data[thread_count].line), file) != NULL) {
        line_data[thread_count].line[strcspn(line_data[thread_count].line, "\n")] = 0; // Remove newline
        if (pthread_create(&threads[thread_count], NULL, analyze_sentiment, (void *)&line_data[thread_count]) != 0) {
            perror("Error creating thread");
            fclose(file);
            return EXIT_FAILURE;
        }
        thread_count++;
    }

    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
        print_sentiment_result(&line_data[i]);
    }

    fclose(file);
    return EXIT_SUCCESS;
}