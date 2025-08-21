//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACY_LENGTH 50
#define MAX_CONSPIRACY_WORDS 10
#define MAX_CONSPIRACIES 100

typedef struct {
    char name[MAX_CONSPIRACY_LENGTH];
    char theory[MAX_CONSPIRACY_LENGTH];
} Conspiracy;

Conspiracy conspiracies[MAX_CONSPIRACIES];
int num_conspiracies = 0;

void generate_conspiracy() {
    char name[MAX_CONSPIRACY_LENGTH];
    char theory[MAX_CONSPIRACY_LENGTH];

    int num_words = rand() % MAX_CONSPIRACY_WORDS + 1;
    int i;

    for (i = 0; i < num_words; i++) {
        char word[10];
        sprintf(word, "word%d", i+1);
        strcat(name, word);
        strcat(name, " ");
    }

    strcat(name, "Conspiracy");

    for (i = 0; i < num_words; i++) {
        char word[10];
        sprintf(word, "word%d", i+1);
        strcat(theory, word);
        strcat(theory, " ");
    }

    strcat(theory, "Theory");

    strcpy(conspiracies[num_conspiracies].name, name);
    strcpy(conspiracies[num_conspiracies].theory, theory);

    num_conspiracies++;
}

void print_conspiracies() {
    int i;

    for (i = 0; i < num_conspiracies; i++) {
        printf("%s: %s\n", conspiracies[i].name, conspiracies[i].theory);
    }
}

int main() {
    srand(time(NULL));

    int i;

    for (i = 0; i < MAX_CONSPIRACIES; i++) {
        generate_conspiracy();
    }

    print_conspiracies();

    return 0;
}