//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

typedef struct {
    char* word;
    int count;
} WordCount;

typedef struct {
    char* text;
    int num_words;
    WordCount* words;
} TextData;

pthread_mutex_t mutex;

void* word_counter(void* arg) {
    TextData* data = (TextData*) arg;

    for (int i = 0; i < data->num_words; i++) {
        pthread_mutex_lock(&mutex);
        for (int j = 0; j < data->num_words; j++) {
            if (strcmp(data->words[i].word, data->words[j].word) == 0) {
                data->words[j].count++;
                break;
            }
        }
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main() {
    pthread_t threads[4];

    char* text = "This is a test of the word frequency counter. "
                  "This is a test to see how well it works. "
                  "This is a test to see how many times each word appears.";

    int num_words = 0;
    for (char* p = text; *p != '\0'; p++) {
        if (*p == ' ') {
            num_words++;
        }
    }
    num_words++;

    TextData data = {text, num_words, malloc(sizeof(WordCount) * num_words)};

    char* word = strtok(text, " ");
    for (int i = 0; i < num_words; i++) {
        data.words[i].word = malloc(strlen(word) + 1);
        strcpy(data.words[i].word, word);
        data.words[i].count = 0;
        word = strtok(NULL, " ");
    }

    for (int i = 0; i < 4; i++) {
        pthread_create(&threads[i], NULL, word_counter, &data);
    }

    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", data.words[i].word, data.words[i].count);
        free(data.words[i].word);
    }
    free(data.words);

    return 0;
}