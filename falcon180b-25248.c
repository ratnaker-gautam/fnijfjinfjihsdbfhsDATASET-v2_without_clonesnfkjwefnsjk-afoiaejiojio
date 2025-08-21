//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100

struct fortune {
    char text[80];
    int length;
};

void generate_fortunes(struct fortune fortunes[], int count) {
    const char * const adjectives[] = {
        "miserable", "happy", "lonely", "exciting", "boring",
        "successful", "unlucky", "romantic", "dull", "thrilling"
    };
    const char * const nouns[] = {
        "life", "future", "love", "career", "journey"
    };
    const char * const verbs[] = {
        "will be", "awaits", "holds", "brings", "leads to"
    };

    srand(time(NULL));

    for (int i = 0; i < count; i++) {
        int adjective_index = rand() % sizeof(adjectives) / sizeof(adjectives[0]);
        int noun_index = rand() % sizeof(nouns) / sizeof(nouns[0]);
        int verb_index = rand() % sizeof(verbs) / sizeof(verbs[0]);

        snprintf(fortunes[i].text, sizeof(fortunes[i].text), "%s %s %s %s.",
                adjectives[adjective_index], nouns[noun_index], verbs[verb_index],
                adjectives[adjective_index]);
        fortunes[i].length = strlen(fortunes[i].text);
    }
}

void print_fortune(const struct fortune *fortune) {
    printf("%s\n", fortune->text);
}

int main(void) {
    struct fortune fortunes[MAX_FORTUNES];
    int fortune_count = 0;

    while (fortune_count < MAX_FORTUNES) {
        generate_fortunes(fortunes, MAX_FORTUNES - fortune_count);
        fortune_count += sizeof(fortunes) / sizeof(fortunes[0]);
    }

    int choice;
    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("How many fortunes would you like? ");
        scanf("%d", &choice);
    } while (choice <= 0 || choice > MAX_FORTUNES);

    for (int i = 0; i < choice; i++) {
        print_fortune(&fortunes[i]);
    }

    return 0;
}