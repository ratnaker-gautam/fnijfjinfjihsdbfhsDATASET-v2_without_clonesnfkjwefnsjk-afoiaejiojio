//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 20

struct word {
    char word[MAX_WORD_LEN];
    int len;
};

void init_words(struct word *words) {
    int i;
    for (i = 0; i < MAX_WORDS; ++i) {
        words[i].len = rand() % MAX_WORD_LEN + 1;
        words[i].word[0] = 'a' + rand() % 26;
        int j;
        for (j = 1; j < words[i].len; ++j) {
            words[i].word[j] = 'a' + rand() % 26;
        }
        words[i].word[words[i].len] = '\0';
    }
}

int main() {
    srand(time(NULL));
    struct word words[MAX_WORDS];
    init_words(words);

    int score = 0;
    int missed_words = 0;
    int total_words = 0;

    printf("Welcome to the typing speed test!\n");
    printf("You will be given %d words to type.\n", MAX_WORDS);
    printf("Each word is worth %d points.\n", MAX_WORD_LEN);
    printf("You have %d seconds to complete the test.\n\n", 60);

    clock_t start_time = clock();
    while (clock() - start_time < CLOCKS_PER_SEC * 60) {
        int word_index = rand() % MAX_WORDS;
        struct word *word = &words[word_index];

        printf("%s ", word->word);
        fflush(stdout);

        char input[MAX_WORD_LEN + 1];
        fgets(input, MAX_WORD_LEN + 1, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, word->word) == 0) {
            ++score;
        } else {
            --score;
            missed_words++;
        }

        ++total_words;
    }

    clock_t end_time = clock();

    double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;
    int words_per_minute = (int)((double)total_words / time_taken * 60);

    printf("\nTest complete!\n");
    printf("You scored %d out of %d (%.2f%% accuracy).\n", score, MAX_WORDS, 100.0 * score / MAX_WORDS);
    printf("You missed %d words.\n", missed_words);
    printf("You typed %d words per minute.\n", words_per_minute);

    return 0;
}