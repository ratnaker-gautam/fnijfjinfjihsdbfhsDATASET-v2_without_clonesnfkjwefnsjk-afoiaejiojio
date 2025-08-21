//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 15
#define MAX_TEST_TIME 60 // seconds

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

void generate_words(Word *words) {
    srand(time(NULL));
    for (int i = 0; i < MAX_WORDS; i++) {
        char c;
        int len = rand() % MAX_WORD_LENGTH + 1;
        for (int j = 0; j < len; j++) {
            do {
                c = rand() % 26 + 'a';
            } while (isalpha(c) == 0);
            words[i].word[j] = c;
        }
        words[i].length = len;
    }
}

int main() {
    Word words[MAX_WORDS];
    generate_words(words);

    int num_correct = 0;
    int num_incorrect = 0;
    int num_missed = 0;
    int total_words = 0;

    printf("Welcome to the Typing Speed Test!\n");
    printf("You have %d seconds to type as many words as you can.\n", MAX_TEST_TIME);
    printf("Press ENTER to start the test.\n");
    getchar();

    time_t start_time = time(NULL);

    while (difftime(time(NULL), start_time) < MAX_TEST_TIME) {
        Word word = words[total_words % MAX_WORDS];
        total_words++;

        printf("%s\n", word.word);

        char input[MAX_WORD_LENGTH];
        scanf("%s", input);

        if (strcmp(word.word, input) == 0) {
            num_correct++;
        } else if (strcmp(word.word, "")!= 0) {
            num_incorrect++;
        } else {
            num_missed++;
        }
    }

    printf("\nTest complete!\n");
    printf("You typed %d words correctly.\n", num_correct);
    printf("You typed %d words incorrectly.\n", num_incorrect);
    printf("You missed %d words.\n", num_missed);

    return 0;
}