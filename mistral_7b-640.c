//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>

// ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// |                                                                                                                                                                                                  |
// |  Title: The Enchanted Forest of Characters                                                                                                                                                          |
// |                                                                                                                                                                                                  |
// |  Author: The Mystic Code Weaver                                                                                                                                                                     |
// |                                                                                                                                                                                                  |
// |  Description: A mystical journey through an enchanted forest where every character is a unique and magical being.                                                                                        |
// |                                                                                                                                                                                                  |
// |  Date: 25th of October, in the year of our Lord 2021                                                                                                                                                   |
// |                                                                                                                                                                                                  |
// |  Compilation: gcc -o forest forest.c                                                                                                                                                               |
// |                                                                                                                                                                                                  |
// ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

typedef struct Character {
    char name[32];
    int magic;
    int strength;
} Character;

void print_character(Character c) {
    printf("Name: %s\n", c.name);
    printf("Magic: %d\n", c.magic);
    printf("Strength: %d\n", c.strength);
}

int main() {
    Character eldar = {'Eldar', 10, 5};
    Character gandalf = {'Gandalf', 20, 15};

    printf("The journey begins...\n");
    print_character(eldar);
    print_character(gandalf);

    if (eldar.strength < gandalf.strength) {
        printf("\n%s bows before %s, for he knows %s's strength is greater.\n", eldar.name, gandalf.name, gandalf.name);
    } else {
        printf("\n%s challenges %s to a duel, but %s uses his magic to defeat %s.\n", eldar.name, gandalf.name, gandalf.name, eldar.name);
    }

    return 0;
}