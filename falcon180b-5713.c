//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20
#define MAX_NUM_WORDS 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

int main() {
    srand(time(NULL));

    Word words[MAX_NUM_WORDS];
    int num_words = 0;

    FILE *file = fopen("words.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word = strtok(line, " ");
        while (word!= NULL) {
            if (num_words >= MAX_NUM_WORDS) {
                printf("Too many words in file.\n");
                fclose(file);
                return 1;
            }
            strcpy(words[num_words].word, word);
            words[num_words].length = strlen(word);
            num_words++;
            word = strtok(NULL, " ");
        }
    }

    fclose(file);

    int score = 0;
    int num_correct = 0;
    int num_incorrect = 0;
    Word current_word;
    char input[MAX_WORD_LENGTH];

    for (int i = 0; i < num_words; i++) {
        current_word = words[i];
        printf("Word %d: ", i+1);
        for (int j = 0; j < current_word.length; j++) {
            printf("_");
        }
        printf("\n");

        fflush(stdin);
        fgets(input, MAX_WORD_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, current_word.word) == 0) {
            num_correct++;
            score += current_word.length;
        } else {
            num_incorrect++;
        }
    }

    printf("Your final score is %d out of %d.\n", score, num_words);
    printf("You got %d correct and %d incorrect.\n", num_correct, num_incorrect);

    return 0;
}