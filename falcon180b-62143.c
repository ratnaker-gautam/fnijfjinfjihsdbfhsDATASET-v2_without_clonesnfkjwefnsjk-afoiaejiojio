//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_FORTUNES 100
#define MAX_LENGTH 80

typedef struct {
    char text[MAX_LENGTH];
    int length;
} fortune;

void generate_fortune(fortune* f) {
    char* verbs[] = {"will", "might", "should", "could", "would", "can", "may"};
    char* nouns[] = {"love", "wealth", "success", "happiness", "adventure", "knowledge", "peace"};
    char* articles[] = {"the", "a", "an"};
    char* prepositions[] = {"in", "on", "with", "to", "for", "by", "at"};

    srand(time(NULL));
    int verb_index = rand() % 7;
    int noun_index = rand() % 7;
    int article_index = rand() % 3;
    int preposition_index = rand() % 7;

    sprintf(f->text, "Sherlock %s %s %s %s %s %s.",
            articles[article_index],
            verbs[verb_index],
            nouns[noun_index],
            prepositions[preposition_index],
            nouns[noun_index],
            verbs[verb_index]);

    f->length = strlen(f->text);
}

void print_fortune(fortune* f) {
    printf("Your fortune: %s\n", f->text);
}

int main() {
    fortune fortunes[MAX_FORTUNES];

    int i;
    for (i = 0; i < MAX_FORTUNES; i++) {
        generate_fortune(&fortunes[i]);
    }

    int choice;
    printf("Welcome to Sherlock's Automated Fortune Teller!\n");
    printf("How many fortunes would you like to hear? ");
    scanf("%d", &choice);

    if (choice > MAX_FORTUNES || choice < 1) {
        printf("I'm sorry, that is not a valid number of fortunes.\n");
        return 1;
    }

    printf("Here are your fortunes:\n");
    for (i = 0; i < choice; i++) {
        print_fortune(&fortunes[i]);
    }

    return 0;
}