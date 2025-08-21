//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CONSPIRACY_LENGTH 100
#define MAX_CONSPIRACY_WORDS 10
#define MAX_CONSPIRACY_ACTORS 5
#define MAX_CONSPIRACY_LOCATIONS 5
#define MAX_CONSPIRACY_EVENTS 5

typedef struct {
    char *name;
    char *description;
} ConspiracyTheory;

ConspiracyTheory generate_conspiracy_theory(void) {
    ConspiracyTheory theory = {0};
    char *words[MAX_CONSPIRACY_WORDS];
    int num_words = 0;
    int i;

    // Generate random words
    srand(time(NULL));
    for (i = 0; i < MAX_CONSPIRACY_WORDS && num_words < MAX_CONSPIRACY_LENGTH; i++) {
        char word[20];
        sprintf(word, "word%d", i);
        words[i] = word;
        num_words++;
    }

    // Shuffle the words
    for (i = 0; i < num_words; i++) {
        int j = rand() % num_words;
        char *temp = words[i];
        words[i] = words[j];
        words[j] = temp;
    }

    // Join the words into a theory
    theory.description = malloc(num_words * 20);
    strcpy(theory.description, "The ");
    for (i = 0; i < num_words - 1; i++) {
        strcat(theory.description, words[i]);
        strcat(theory.description, " ");
    }
    strcat(theory.description, words[num_words - 1]);
    strcat(theory.description, " Conspiracy Theory");

    return theory;
}

void print_conspiracy_theory(ConspiracyTheory theory) {
    printf("The %s\n", theory.description);
}

int main(void) {
    ConspiracyTheory theory = generate_conspiracy_theory();
    print_conspiracy_theory(theory);

    return 0;
}