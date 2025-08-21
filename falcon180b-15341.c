//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10

struct thread_data {
    char *word;
    int index;
};

void *check_palindrome(void *arg) {
    struct thread_data *data = arg;
    char *word = data->word;
    int index = data->index;

    int len = strlen(word);
    int mid = len / 2;

    if (len == 0 || len == 1) {
        return (void*)1;
    }

    if (index >= mid) {
        if (word[index]!= word[len - index - 1]) {
            return (void*)0;
        }
    } else {
        if (word[index]!= word[index + 1]) {
            return (void*)0;
        }
    }

    return (void*)1;
}

int main() {
    pthread_t threads[MAX_THREADS];
    struct thread_data data[MAX_THREADS];
    char *words[] = {"racecar", "level", "deified", "A man a plan a canal Panama", "Was it a car or a cat I saw?"};
    int num_words = sizeof(words) / sizeof(char*);

    for (int i = 0; i < num_words; i++) {
        data[i].word = words[i];
        data[i].index = 0;
    }

    for (int i = 0; i < num_words; i++) {
        pthread_create(&threads[i], NULL, check_palindrome, &data[i]);
    }

    for (int i = 0; i < num_words; i++) {
        void *result;
        pthread_join(threads[i], &result);

        if (result == NULL) {
            printf("%s is not a palindrome\n", words[i]);
        } else {
            printf("%s is a palindrome\n", words[i]);
        }
    }

    return 0;
}