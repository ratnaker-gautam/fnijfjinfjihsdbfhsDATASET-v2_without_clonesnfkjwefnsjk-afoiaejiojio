//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_FORTUNES 50
#define MAX_FORTUNE_LENGTH 80

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
    int length;
} Fortune;

Fortune fortunes[MAX_FORTUNES];
int num_fortunes;

void generate_fortune(Fortune* fortune) {
    char* verbs[] = {"will", "might", "should", "could", "would"};
    char* nouns[] = {"love", "success", "wealth", "happiness", "adventure"};
    char* articles[] = {"the", "a", "an"};

    srand(time(NULL));
    int verb_index = rand() % 5;
    int noun_index = rand() % 5;
    int article_index = rand() % 3;

    sprintf(fortune->text, "%s %s %s %s.", articles[article_index],
            nouns[noun_index], verbs[verb_index], (rand() % 2)? "you." : "someone.");
    fortune->length = strlen(fortune->text);
}

void print_fortune(Fortune* fortune) {
    printf("%s\n", fortune->text);
}

int main() {
    int choice;

    srand(time(NULL));
    for (int i = 0; i < MAX_FORTUNES; i++) {
        generate_fortune(&fortunes[i]);
    }

    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("How many fortunes would you like to hear? ");
        scanf("%d", &choice);
    } while (choice <= 0 || choice > num_fortunes);

    for (int i = 0; i < choice; i++) {
        int fortune_index = rand() % num_fortunes;
        print_fortune(&fortunes[fortune_index]);
    }

    return 0;
}