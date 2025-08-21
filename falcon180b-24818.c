//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>
#include <stdbool.h>

typedef struct {
    char *word;
    int count;
} WordCount;

typedef struct {
    char *word;
    bool is_correct;
} SpellCheckResult;

void *spell_check_thread(void *arg) {
    char *word = (char *) arg;
    bool is_correct = true;
    char *correct_word = "correct";
    int i;

    for (i = 0; i < strlen(word); i++) {
        if (tolower(word[i])!= tolower(correct_word[i])) {
            is_correct = false;
            break;
        }
    }

    SpellCheckResult result = {word, is_correct};
    pthread_exit(&result);
}

void count_words(char *sentence, int num_threads) {
    pthread_t threads[num_threads];
    WordCount word_counts[num_threads];
    int i;

    for (i = 0; i < num_threads; i++) {
        word_counts[i].word = strtok(sentence, " ");
        pthread_create(&threads[i], NULL, spell_check_thread, word_counts[i].word);
        sentence = NULL;
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], (void **) &word_counts[i]);
        printf("Thread %d finished. Word: %s, Count: %d\n", i, word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    char sentence[] = "This is a test of the spell checking program.";
    int num_threads = 4;

    count_words(sentence, num_threads);

    return 0;
}