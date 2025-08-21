//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 20
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

Word words[MAX_WORDS];

void generate_random_words() {
    srand(time(NULL));
    for (int i = 0; i < MAX_WORDS; i++) {
        int length = rand() % (MAX_WORD_LENGTH - 1) + 1;
        char word[MAX_WORD_LENGTH];
        for (int j = 0; j < length; j++) {
            char c = 'a' + rand() % 26;
            word[j] = c;
        }
        word[length] = '\0';
        strcpy(words[i].word, word);
        words[i].length = length;
    }
}

int main() {
    generate_random_words();
    int correct_count = 0;
    int wrong_count = 0;
    int score = 0;
    int total_words = 0;
    int elapsed_time = 0;
    char input[MAX_WORD_LENGTH];
    int input_length;
    int word_index = 0;
    clock_t start_time = clock();

    printf("Welcome to the C Typing Speed Test!\n");
    printf("You will have 1 minute to type as many words as possible.\n");
    printf("Press Enter to begin...\n");
    getchar();

    while (elapsed_time < 60) {
        printf("Type the word '%s' (%d letters): ", words[word_index].word, words[word_index].length);
        scanf("%s", input);
        input_length = strlen(input);

        if (input_length == words[word_index].length && strcmp(input, words[word_index].word) == 0) {
            correct_count++;
        } else {
            wrong_count++;
        }

        total_words++;
        word_index = (word_index + 1) % MAX_WORDS;

        elapsed_time = (int) ((double) clock() - start_time) / CLOCKS_PER_SEC;
    }

    score = (int) ((double) correct_count / total_words * 100);

    printf("\nTest complete!\n");
    printf("You typed %d words in %d seconds.\n", total_words, elapsed_time);
    printf("Your accuracy score is %d%%.\n", score);
    printf("You got %d words correct and %d words wrong.\n", correct_count, wrong_count);

    return 0;
}