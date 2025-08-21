//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 50
#define MAX_WORD_LENGTH 20
#define TIME_LIMIT 30

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

void generate_words(Word words[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        char word[MAX_WORD_LENGTH];
        int length = rand() % (MAX_WORD_LENGTH + 1);
        for (int j = 0; j < length; j++) {
            word[j] = rand() % 26 + 'a';
        }
        word[length] = '\0';
        strcpy(words[i].word, word);
        words[i].length = length;
    }
}

int main() {
    srand(time(NULL));
    Word words[MAX_WORDS];
    generate_words(words);

    int score = 0;
    int correct = 0;
    int incorrect = 0;
    int time_left = TIME_LIMIT;

    printf("Welcome to the Typing Speed Test!\n");
    printf("You have %d seconds to type as many words as possible.\n", TIME_LIMIT);
    printf("Press enter to begin...\n");
    getchar();

    for (int i = 0; i < MAX_WORDS && time_left > 0; i++) {
        printf("%s ", words[i].word);
        char input[MAX_WORD_LENGTH];
        scanf("%s", input);

        if (strcmp(input, words[i].word) == 0) {
            correct++;
        } else {
            incorrect++;
        }

        score += words[i].length;

        if (i == MAX_WORDS - 1) {
            time_left = 0;
        } else {
            time_left--;
        }
    }

    printf("\nTest complete!\n");
    printf("You typed %d words correctly and %d words incorrectly.\n", correct, incorrect);
    printf("Your score is %d points.\n", score);

    return 0;
}