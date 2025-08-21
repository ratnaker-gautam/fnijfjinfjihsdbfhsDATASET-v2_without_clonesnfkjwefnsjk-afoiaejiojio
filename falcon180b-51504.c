//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_LUCKY_NUMBERS 100
#define MAX_FORTUNE_LENGTH 80
#define MAX_NUM_FORTUNES 1000

typedef struct {
    char text[MAX_FORTUNE_LENGTH];
    int lucky_number;
} fortune;

typedef struct {
    fortune fortunes[MAX_NUM_FORTUNES];
    int num_fortunes;
} fortune_set;

void generate_random_fortune(fortune* fortune) {
    char* verb = "will";
    char* noun = "happiness";
    char* adjective = "great";

    if (rand() % 2 == 0) {
        verb = "might";
    }

    if (rand() % 2 == 0) {
        noun = "misfortune";
    }

    if (rand() % 2 == 0) {
        adjective = "terrible";
    }

    sprintf(fortune->text, "Your future %s be filled with %s and %s.", verb, noun, adjective);
}

void generate_fortunes(fortune_set* set) {
    for (int i = 0; i < set->num_fortunes; i++) {
        generate_random_fortune(&set->fortunes[i]);
    }
}

int main() {
    srand(time(NULL));

    fortune_set set;
    set.num_fortunes = 0;

    char input[MAX_FORTUNE_LENGTH];
    while (true) {
        printf("Enter a fortune (or type 'quit' to finish):\n");
        fgets(input, MAX_FORTUNE_LENGTH, stdin);

        if (strcmp(input, "quit") == 0) {
            break;
        }

        fortune* fortune = &set.fortunes[set.num_fortunes++];
        strcpy(fortune->text, input);
        generate_random_fortune(fortune);
    }

    printf("Generating %d fortunes...\n", set.num_fortunes);
    generate_fortunes(&set);

    printf("Your lucky numbers are: ");
    for (int i = 0; i < MAX_LUCKY_NUMBERS && i < set.num_fortunes; i++) {
        printf("%d ", set.fortunes[i].lucky_number);
    }

    return 0;
}