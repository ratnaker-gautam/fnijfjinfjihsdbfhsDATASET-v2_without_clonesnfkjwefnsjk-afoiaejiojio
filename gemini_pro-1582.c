//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: authentic
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORDS 100

typedef struct {
    char* word;
    int length;
} Word;

typedef struct {
    Word words[MAX_WORDS];
    int num_words;
} WordList;

WordList create_word_list(char* filename) {
    WordList word_list;
    word_list.num_words = 0;

    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("fopen");
        return word_list;
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file)) {
        char* word = strtok(buffer, " ");
        while (word != NULL) {
            word_list.words[word_list.num_words].word = strdup(word);
            word_list.words[word_list.num_words].length = strlen(word);
            word_list.num_words++;
            word = strtok(NULL, " ");
        }
    }

    fclose(file);

    return word_list;
}

void free_word_list(WordList word_list) {
    for (int i = 0; i < word_list.num_words; i++) {
        free(word_list.words[i].word);
    }
}

void print_word_list(WordList word_list) {
    for (int i = 0; i < word_list.num_words; i++) {
        printf("%s (%d)\n", word_list.words[i].word, word_list.words[i].length);
    }
}

int main(void) {
    WordList word_list = create_word_list("words.txt");
    if (word_list.num_words == 0) {
        fprintf(stderr, "Error: could not load word list\n");
        return EXIT_FAILURE;
    }

    printf("Welcome to the Typing Speed Test!\n");
    printf("Press any key to start...\n");
    getchar();

    time_t start_time = time(NULL);

    int num_words_typed = 0;
    int num_correct_words = 0;
    char input[1024];

    while (true) {
        int random_index = rand() % word_list.num_words;
        Word word = word_list.words[random_index];

        printf("%s\n", word.word);

        fgets(input, sizeof(input), stdin);

        if (strcmp(input, word.word) == 0) {
            num_correct_words++;
        }

        num_words_typed++;

        if (num_words_typed >= 100) {
            break;
        }
    }

    time_t end_time = time(NULL);
    double time_taken = difftime(end_time, start_time);

    double wpm = num_words_typed / time_taken * 60;

    printf("\nYour WPM is: %.2f\n", wpm);

    free_word_list(word_list);

    return EXIT_SUCCESS;
}