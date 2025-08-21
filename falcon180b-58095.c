//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>

#define MAX_FORTUNES 100
#define MAX_FORTUNE_LENGTH 80

struct fortune {
    char text[MAX_FORTUNE_LENGTH];
    int length;
};

void generate_fortunes(struct fortune fortunes[MAX_FORTUNES]) {
    int i;
    for (i = 0; i < MAX_FORTUNES; i++) {
        char *verb = "will";
        char *object = "happen";
        char *article = "a";
        char *adjective = "interesting";
        char *preposition = "in";
        char *noun = "your future";

        int fortune_length = sprintf(fortunes[i].text, "You %s %s %s %s %s %s.", verb, article, adjective, preposition, noun);
        fortunes[i].length = fortune_length;
    }
}

int main() {
    struct fortune fortunes[MAX_FORTUNES];
    generate_fortunes(fortunes);

    int choice;
    char input[10];

    srand(time(NULL));
    int random_index = rand() % MAX_FORTUNES;

    printf("Welcome to the Automated Fortune Teller!\n");
    printf("I will tell you %d fortunes.\n", MAX_FORTUNES);

    int i;
    for (i = 0; i < MAX_FORTUNES; i++) {
        if (i == random_index) {
            printf("Your fortune: %s\n", fortunes[i].text);
        } else {
            printf("%d. %s\n", i+1, fortunes[i].text);
        }
    }

    printf("\nDo you want to hear another fortune? (y/n): ");
    scanf("%s", input);

    while (tolower(input[0]) == 'y') {
        generate_fortunes(fortunes);

        int random_index = rand() % MAX_FORTUNES;

        printf("\nYour fortune: %s\n", fortunes[random_index].text);

        printf("\nDo you want to hear another fortune? (y/n): ");
        scanf("%s", input);
    }

    return 0;
}