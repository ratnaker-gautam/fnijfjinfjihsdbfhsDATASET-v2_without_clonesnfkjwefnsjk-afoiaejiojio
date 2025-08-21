//Falcon2-11B DATASET v1.0 Category: Spam Detection System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>

#define MAX_THREADS 10
#define MAX_MSG 1000

typedef struct {
    char msg[MAX_MSG];
    bool is_spam;
} Message;

typedef struct {
    pthread_t thread;
    Message *msg;
    int index;
} ThreadData;

void *detect_spam(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    char *word_list[] = {"spam", "eggs", "bacon", "ham", "cheese"};
    int len = sizeof(word_list)/sizeof(word_list[0]);

    int i, j;
    for (i = 0; i < MAX_MSG; i++) {
        for (j = 0; j < len; j++) {
            if (strstr(data->msg[i].msg, word_list[j])) {
                data->msg[i].is_spam = true;
                break;
            }
        }
    }

    pthread_exit(NULL);
}

int main() {
    Message messages[MAX_MSG];
    bool is_spam[MAX_MSG];

    for (int i = 0; i < MAX_MSG; i++) {
        messages[i].is_spam = false;
    }

    pthread_t threads[MAX_THREADS];
    ThreadData thread_data[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        thread_data[i].index = i;
        thread_data[i].msg = &messages[i];
        thread_data[i].thread = 0;

        pthread_create(&thread_data[i].thread, NULL, detect_spam, (void *)&thread_data[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(thread_data[i].thread, NULL);
    }

    for (int i = 0; i < MAX_MSG; i++) {
        if (messages[i].is_spam) {
            printf("%s is a spam message\n", messages[i].msg);
        } else {
            printf("%s is a non-spam message\n", messages[i].msg);
        }
    }

    return 0;
}