//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 50

char words[MAX_WORDS][WORD_LENGTH];
int indices[MAX_WORDS];

void fill_words(void) {
    FILE *fp;
    int i = 0;

    fp = fopen("words.txt", "r");
    if (fp == NULL) {
        fprintf(stderr, "Could not open file 'words.txt'\n");
        exit(EXIT_FAILURE);
    }

    while (fgets(words[i], WORD_LENGTH, fp) != NULL) {
        indices[i] = i;
        i++;
    }

    fclose(fp);
}

void shuffle_indices(int *arr, int size) {
    int i, j, temp;

    for (i = size - 1; i > 0; i--) {
        j = rand() % (i + 1);

        temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void print_words(int *indices, int count) {
    int i;

    for (i = 0; i < count; i++) {
        printf("%s ", words[indices[i]]);
    }

    printf("\n");
}

int main() {
    int i, count, start_time, elapsed_time;

    fill_words();

    srand(time(NULL));
    shuffle_indices(indices, MAX_WORDS);

    count = MAX_WORDS;
    start_time = time(NULL);

    for (i = 0; i < count; i++) {
        printf("%s ", words[indices[i]]);
        fflush(stdout);
        usleep(50000); // Give the terminal some time to print the word

        getchar(); // Read the user's input (the typed word)
    }

    elapsed_time = time(NULL) - start_time;

    printf("\nTotal time taken: %d seconds\n", elapsed_time);

    return 0;
}