//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORD_LENGTH 20
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} word_t;

word_t words[MAX_WORDS];
int num_words = 0;

void load_words(const char* filename) {
    FILE* f = fopen(filename, "r");
    if (f == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, sizeof(line), f)!= NULL) {
        char* word = strtok(line, " \t\n");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: too many words in file %s\n", filename);
                exit(1);
            }
            strncpy(words[num_words].word, word, MAX_WORD_LENGTH);
            words[num_words].length = strlen(word);
            num_words++;
            word = strtok(NULL, " \t\n");
        }
    }

    fclose(f);
}

void generate_random_word(char* word, int max_length) {
    int length = rand() % max_length + 1;
    for (int i = 0; i < length; i++) {
        word[i] = rand() % 26 + 'a';
    }
    word[length] = '\0';
}

int main() {
    char input[MAX_WORD_LENGTH];
    char correct_word[MAX_WORD_LENGTH];
    int score = 0;
    int num_correct = 0;
    int num_words_typed = 0;
    int num_words_correct = 0;

    srand(time(NULL));

    load_words("words.txt");

    for (int i = 0; i < num_words; i++) {
        strcpy(correct_word, words[i].word);
        generate_random_word(input, words[i].length);

        printf("Type the word: %s\n", input);
        fflush(stdout);

        char response[MAX_WORD_LENGTH];
        scanf("%s", response);

        if (strcmp(response, correct_word) == 0) {
            num_correct++;
            num_words_correct++;
        } else {
            printf("Incorrect. The correct word is: %s\n", correct_word);
        }

        num_words_typed++;
    }

    printf("Your final score is %d out of %d words (%d%%).\n", num_correct, num_words_typed, (int) ((float) num_correct / num_words_typed * 100));

    return 0;
}