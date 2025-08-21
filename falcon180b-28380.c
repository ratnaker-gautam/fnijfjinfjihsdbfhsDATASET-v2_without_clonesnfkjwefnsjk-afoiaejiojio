//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <pthread.h>

#define MAX_WORD_LENGTH 64
#define NUM_THREADS 4

typedef struct {
    char word[MAX_WORD_LENGTH];
    bool is_correct;
} WordInfo;

void *spell_check_thread(void *arg) {
    WordInfo *word_info = (WordInfo *) arg;
    char *word = word_info->word;
    bool is_correct = word_info->is_correct;

    if (is_correct) {
        printf("%s is spelled correctly.\n", word);
    } else {
        printf("%s is spelled incorrectly.\n", word);
    }

    return NULL;
}

int main() {
    FILE *input_file;
    char input_buffer[1024];
    char word[MAX_WORD_LENGTH];
    bool is_correct = true;

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    pthread_t threads[NUM_THREADS];
    WordInfo word_info[NUM_THREADS];

    while (fgets(input_buffer, sizeof(input_buffer), input_file)!= NULL) {
        strcpy(word, input_buffer);
        tolower(word);

        if (strlen(word) > MAX_WORD_LENGTH) {
            printf("%s is too long.\n", word);
            continue;
        }

        is_correct = true;
        for (int i = 0; i < strlen(word); i++) {
            if (!isalpha(word[i])) {
                is_correct = false;
                break;
            }
        }

        if (is_correct) {
            printf("%s is spelled correctly.\n", word);
        } else {
            for (int i = 0; i < NUM_THREADS; i++) {
                if (pthread_create(&threads[i], NULL, spell_check_thread, &word_info[i])!= 0) {
                    printf("Error creating thread.\n");
                    return 1;
                }
            }

            for (int i = 0; i < NUM_THREADS; i++) {
                if (pthread_join(threads[i], NULL)!= 0) {
                    printf("Error joining thread.\n");
                    return 1;
                }
            }
        }
    }

    if (fclose(input_file)!= 0) {
        printf("Error closing input file.\n");
        return 1;
    }

    return 0;
}