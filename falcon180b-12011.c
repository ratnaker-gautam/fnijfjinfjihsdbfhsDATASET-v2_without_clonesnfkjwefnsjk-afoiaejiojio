//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

void generate_words(Word words[], int num_words) {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    int i = 0;

    fp = fopen("words.txt", "r");
    if (fp == NULL) {
        printf("Error: Cannot open words.txt\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        words[i].length = strlen(line);
        strcpy(words[i].word, line);
        i++;
    }

    fclose(fp);
}

int main() {
    int num_words, num_correct, num_incorrect, num_skipped;
    Word words[MAX_WORDS];
    char input[MAX_WORD_LENGTH];
    int word_index, i;
    double speed;
    time_t start_time, end_time;

    srand(time(NULL));
    num_words = rand() % MAX_WORDS + 1;

    generate_words(words, num_words);

    printf("Welcome to the Typing Speed Test!\n");
    printf("You will be typing %d words.\n\n", num_words);

    start_time = time(NULL);
    for (i = 0; i < num_words; i++) {
        word_index = rand() % num_words;
        printf("%s ", words[word_index].word);
        fgets(input, MAX_WORD_LENGTH, stdin);
        if (strcmp(input, words[word_index].word) == 0) {
            num_correct++;
        } else {
            num_incorrect++;
        }
    }

    end_time = time(NULL);

    num_skipped = num_words - num_correct - num_incorrect;
    speed = (double)num_correct / (double)(end_time - start_time);

    printf("\nResults:\n");
    printf("Correct: %d\n", num_correct);
    printf("Incorrect: %d\n", num_incorrect);
    printf("Skipped: %d\n", num_skipped);
    printf("Speed: %.2f WPM\n", speed);

    return 0;
}