//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 20

typedef struct {
    char *words[MAX_WORDS];
    int num_words;
    int word_index;
    int num_correct;
    int num_incorrect;
    int start_time;
} test_data;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

void *input_thread(void *arg) {
    test_data *data = (test_data *)arg;

    while (1) {
        char input[MAX_WORD_LEN + 1];
        scanf("%s", input);

        pthread_mutex_lock(&mutex);
        if (data->word_index >= data->num_words) {
            pthread_cond_signal(&cond);
            pthread_mutex_unlock(&mutex);
            break;
        }

        if (strcmp(input, data->words[data->word_index]) == 0) {
            data->num_correct++;
        } else {
            data->num_incorrect++;
        }
        data->word_index++;
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

void *timer_thread(void *arg) {
    test_data *data = (test_data *)arg;

    sleep(60);

    pthread_mutex_lock(&mutex);
    data->word_index = data->num_words;
    pthread_cond_signal(&cond);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main() {
    test_data data;
    data.num_words = 0;
    data.word_index = 0;
    data.num_correct = 0;
    data.num_incorrect = 0;
    data.start_time = time(NULL);

    char line[MAX_WORD_LEN + 1];
    while (fgets(line, MAX_WORD_LEN + 1, stdin) != NULL) {
        data.words[data.num_words] = strdup(line);
        data.num_words++;
    }

    pthread_t input_thread_id, timer_thread_id;
    pthread_create(&input_thread_id, NULL, input_thread, &data);
    pthread_create(&timer_thread_id, NULL, timer_thread, &data);

    pthread_join(input_thread_id, NULL);
    pthread_join(timer_thread_id, NULL);

    int elapsed_time = time(NULL) - data.start_time;
    float wpm = ((float)data.num_correct / 5) * (60 / elapsed_time);

    printf("Words per minute: %.2f\n", wpm);
    printf("Correct: %d\n", data.num_correct);
    printf("Incorrect: %d\n", data.num_incorrect);

    for (int i = 0; i < data.num_words; i++) {
        free(data.words[i]);
    }

    return 0;
}