//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_OF_WORDS 1000
#define MAX_WORD_SIZE 50

typedef struct {
    char word[MAX_WORD_SIZE];
    int len;
} Word;

void init_words(Word *words) {
    FILE *fp;
    char line[MAX_WORD_SIZE];
    int i = 0;

    fp = fopen("words.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_SIZE, fp)!= NULL) {
        words[i].len = strlen(line);
        strcpy(words[i].word, line);
        i++;
    }

    fclose(fp);
}

int main() {
    Word words[NUM_OF_WORDS];
    int i, j, k, correct = 0, incorrect = 0, total = 0;
    char input[MAX_WORD_SIZE];
    int len;
    clock_t start, end;

    init_words(words);

    printf("Welcome to the Romeo and Juliet Typing Speed Test!\n");
    printf("You will be typing famous quotes from the play.\n");
    printf("Press enter to begin:\n");
    scanf("%c", &input[0]);

    start = clock();

    for (i = 0; i < NUM_OF_WORDS; i++) {
        printf("\nQuote %d:\n", i+1);
        for (j = 0; j < words[i].len; j++) {
            printf("_");
        }
        printf("\n");

        for (k = 0; k < words[i].len; k++) {
            printf("%c", words[i].word[k]);
            usleep(100000); // delay for 100 milliseconds
        }
        printf("\n");

        fflush(stdin);
        scanf("%s", input);

        len = strlen(input);
        if (len == words[i].len && strcmp(input, words[i].word) == 0) {
            correct++;
        } else {
            incorrect++;
        }

        total++;
    }

    end = clock();
    double elapsed_time = ((double) (end - start)) / CLOCKS_PER_SEC;

    printf("\nResults:\n");
    printf("Correct: %d\n", correct);
    printf("Incorrect: %d\n", incorrect);
    printf("Total: %d\n", total);
    printf("Accuracy: %.2f%%\n", ((float) correct / total) * 100);
    printf("Time taken: %.2f seconds\n", elapsed_time);

    return 0;
}