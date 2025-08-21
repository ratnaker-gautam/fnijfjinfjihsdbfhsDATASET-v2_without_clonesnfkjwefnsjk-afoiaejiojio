//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_WORD_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
    int is_palindrome;
} Word;

void *check_palindrome(void *arg) {
    Word *word = (Word *) arg;
    int i, j;

    for (i = 0, j = word->length - 1; i < j; i++, j--) {
        if (word->word[i]!= word->word[j]) {
            word->is_palindrome = 0;
            break;
        }
    }

    if (word->is_palindrome) {
        printf("%s is a palindrome\n", word->word);
    } else {
        printf("%s is not a palindrome\n", word->word);
    }

    return NULL;
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    int num_words = 0;
    Word words[MAX_THREADS];

    file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        strcpy(words[num_words].word, line);
        words[num_words].length = strlen(line);
        num_words++;
    }

    fclose(file);

    pthread_t threads[MAX_THREADS];
    int rc;

    for (int i = 0; i < num_words; i++) {
        rc = pthread_create(&threads[i], NULL, check_palindrome, &words[i]);
        if (rc) {
            printf("Error creating thread %d\n", i);
            exit(1);
        }
    }

    for (int i = 0; i < num_words; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}