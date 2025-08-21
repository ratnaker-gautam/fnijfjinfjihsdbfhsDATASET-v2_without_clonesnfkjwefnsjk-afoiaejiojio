//Falcon-180B DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CONSPIRACIES 100
#define MAX_SENTENCE_LENGTH 50

typedef struct {
    char name[MAX_SENTENCE_LENGTH];
    char verb[MAX_SENTENCE_LENGTH];
    char object[MAX_SENTENCE_LENGTH];
} Conspiracy;

Conspiracy conspiracies[MAX_CONSPIRACIES];

void generate_conspiracy(int index) {
    char* nouns[] = {"government", "aliens", "corporations", "illuminati", "deep state", "secret society", "big pharma", "military", "media", "elites"};
    char* verbs[] = {"controls", "manipulates", "suppresses", "monitors", "influences", "dominates", "conspires", "orchestrates", "engineers", "directs"};
    char* objects[] = {"the world", "society", "politics", "the economy", "the media", "the internet", "the weather", "the environment", "the population", "the truth"};

    srand(time(NULL));
    int random_noun = rand() % 10;
    int random_verb = rand() % 10;
    int random_object = rand() % 10;

    sprintf(conspiracies[index].name, "%s", nouns[random_noun]);
    sprintf(conspiracies[index].verb, "%s", verbs[random_verb]);
    sprintf(conspiracies[index].object, "%s", objects[random_object]);
}

void print_conspiracy(int index) {
    printf("%s %s %s\n", conspiracies[index].name, conspiracies[index].verb, conspiracies[index].object);
}

int main() {
    for (int i = 0; i < MAX_CONSPIRACIES; i++) {
        generate_conspiracy(i);
    }

    int choice;
    printf("Enter the number of conspiracies you want to generate: ");
    scanf("%d", &choice);

    for (int i = 0; i < choice; i++) {
        int index = rand() % MAX_CONSPIRACIES;
        print_conspiracy(index);
    }

    return 0;
}