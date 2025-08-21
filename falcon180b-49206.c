//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define WORD_LENGTH 10

struct word {
    char text[WORD_LENGTH+1];
    int length;
};

void init_words(struct word *words) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].length = rand() % (WORD_LENGTH - 1) + 1;
        words[i].text[0] = 'a' + rand() % 26;
        int j;
        for (j = 1; j < words[i].length; j++) {
            words[i].text[j] = 'a' + rand() % 26;
        }
        words[i].text[words[i].length] = '\0';
    }
}

int main() {
    srand(time(NULL));
    struct word words[MAX_WORDS];
    init_words(words);
    int num_words = rand() % MAX_WORDS;
    int total_length = 0;
    int i;
    for (i = 0; i < num_words; i++) {
        total_length += words[i].length;
    }
    printf("Type the following %d words:\n", num_words);
    int correct = 0;
    for (i = 0; i < num_words; i++) {
        printf("%s ", words[i].text);
        char input[WORD_LENGTH+1];
        fgets(input, WORD_LENGTH+1, stdin);
        int j;
        for (j = 0; j < words[i].length; j++) {
            if (input[j]!= words[i].text[j]) {
                break;
            }
        }
        if (j == words[i].length) {
            correct++;
        }
    }
    printf("\nYou typed %d out of %d words correctly.\n", correct, num_words);
    return 0;
}