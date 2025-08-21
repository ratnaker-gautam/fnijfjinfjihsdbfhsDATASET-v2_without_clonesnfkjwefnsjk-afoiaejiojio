//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    char word[100];
    int length;
    int correct;
} Word;

void generate_word(Word *word) {
    char charset[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    int i = 0;
    while (i < 5) {
        word->word[i] = charset[rand() % strlen(charset)];
        i++;
    }
    word->word[i] = '\0';
    word->length = strlen(word->word);
}

int main() {
    Word word;
    int i, correct = 0, total = 0;
    char input[100];
    int score = 0;
    int time_limit = 60;

    srand(time(NULL));

    printf("Welcome to the Futuristic Typing Speed Test!\n");
    printf("You have %d seconds to type as many words as possible.\n", time_limit);

    while (time_limit > 0) {
        generate_word(&word);
        printf("Word: %s\n", word.word);
        fgets(input, 100, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(word.word, input) == 0) {
            correct++;
        }

        total++;
        time_limit--;
    }

    printf("Time's up!\n");
    printf("You typed %d words, with %d correct.\n", total, correct);
    score = (int) ((float) correct / total * 100);

    printf("Your final score is %d%%\n", score);

    return 0;
}