//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 20
#define MAX_TIME 60

struct word {
    char text[MAX_WORD_LEN + 1];
    int length;
};

void generate_words(struct word *words, int num_words) {
    int i;
    for (i = 0; i < num_words; i++) {
        int length = rand() % MAX_WORD_LEN + 1;
        words[i].length = length;
        int j;
        for (j = 0; j < length; j++) {
            words[i].text[j] = rand() % 26 + 'a';
        }
        words[i].text[length] = '\0';
    }
}

int main() {
    struct word words[MAX_WORDS];
    int num_words = rand() % MAX_WORDS + 1;
    generate_words(words, num_words);

    int correct_words = 0;
    int incorrect_words = 0;
    int total_words = 0;

    srand(time(NULL));
    int word_index = rand() % num_words;

    printf("You have %d seconds to type as many words as possible.\n", MAX_TIME);

    for (int i = 0; i < MAX_TIME; i++) {
        if (total_words >= num_words) {
            break;
        }

        printf("\r%d seconds remaining", MAX_TIME - i);

        char input[MAX_WORD_LEN + 1];
        fgets(input, MAX_WORD_LEN + 1, stdin);
        input[strcspn(input, "\n")] = '\0';

        int input_length = strlen(input);
        if (input_length == words[word_index].length &&
            strcasecmp(input, words[word_index].text) == 0) {
            correct_words++;
        } else {
            incorrect_words++;
        }

        total_words++;
        if (total_words >= num_words) {
            break;
        }

        word_index = (word_index + 1) % num_words;
    }

    printf("\n");

    int accuracy = (correct_words * 100) / num_words;
    printf("You typed %d words, %d of which were correct (%.2f%% accuracy).\n",
           total_words, correct_words, accuracy);

    return 0;
}