//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 100
#define WORD_LENGTH_MIN 5
#define WORD_LENGTH_MAX 15

typedef struct {
    char word[MAX_WORDS][WORD_LENGTH_MAX];
    int length;
} WordList;

void generate_word_list(WordList *word_list) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    srand(time(NULL));
    for (int i = 0; i < MAX_WORDS; ++i) {
        int length = rand() % (WORD_LENGTH_MAX - WORD_LENGTH_MIN + 1) + WORD_LENGTH_MIN;
        word_list->word[i][0] = charset[rand() % strlen(charset)];
        for (int j = 1; j < length; ++j) {
            word_list->word[i][j] = charset[rand() % strlen(charset)];
        }
        word_list->word[i][length] = '\0';
    }
    word_list->length = MAX_WORDS;
}

int main() {
    WordList word_list;
    generate_word_list(&word_list);
    int correct = 0;
    int incorrect = 0;
    int total = 0;
    int start_time = clock();
    char input[WORD_LENGTH_MAX];
    while (1) {
        printf("Type the word '%s': ", word_list.word[total]);
        fflush(stdout);
        if (fgets(input, WORD_LENGTH_MAX, stdin) == NULL) {
            break;
        }
        total++;
        if (strcasecmp(input, word_list.word[total - 1]) == 0) {
            correct++;
        } else {
            incorrect++;
        }
        printf("\n");
    }
    int end_time = clock();
    double elapsed_time = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    printf("You typed %d words correctly and %d words incorrectly.\n", correct, incorrect);
    printf("Your typing speed is %.2f words per second.\n", (double)correct / elapsed_time);
    return 0;
}