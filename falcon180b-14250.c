//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int dice1, dice2;

    // Act 1, Scene 1: The Street Fight
    printf("In fair Verona, where we lay our scene,\n");
    printf("Two households, both alike in dignity,\n");
    printf("In civil brawls, with civil dices they fight,\n");
    printf("To roll the fatal numbers and end their strife.\n\n");

    printf("Enter Tybalt, with his sword and dice:\n");
    printf("Tybalt: \"What, ho! You men, you beasts,\n");
    printf("That quench the fire of your pernicious rage\n");
    printf("With purple fountains issuing from your veins!\"\n\n");

    printf("Enter Benvolio, with his sword and dice:\n");
    printf("Benvolio: \"I do but keep the peace. Put up thy sword,\n");
    printf("Or manage it to part these men with me.\"\n\n");

    // Roll the dice for Tybalt and Benvolio
    dice1 = rand() % 6 + 1;
    dice2 = rand() % 6 + 1;

    printf("Tybalt rolls: %d\n", dice1);
    printf("Benvolio rolls: %d\n\n", dice2);

    if (dice1 > dice2) {
        printf("Tybalt wins the fight!\n");
    } else if (dice2 > dice1) {
        printf("Benvolio wins the fight!\n");
    } else {
        printf("It's a tie! They must fight again.\n\n");
    }

    // Act 3, Scene 1: The Balcony
    printf("But, soft! What light through yonder window breaks?\n");
    printf("It is the east, and Juliet is the sun.\n");
    printf("Arise, fair sun, and kill the envious moon,\n");
    printf("Who is already sick and pale with grief.\n\n");

    printf("Enter Romeo, with his dice:\n");
    printf("Romeo: \"But, soft! What light through yonder window breaks?\n");
    printf("It is the east, and Juliet is the sun.\n");
    printf("Arise, fair sun, and kill the envious moon,\n");
    printf("Who is already sick and pale with grief.\"\n\n");

    // Roll the dice for Romeo
    dice1 = rand() % 6 + 1;

    printf("Romeo rolls: %d\n\n", dice1);

    if (dice1 == 6) {
        printf("Romeo successfully climbs the balcony to be with Juliet.\n");
    } else {
        printf("Romeo falls and injures himself trying to climb the balcony.\n");
    }

    return 0;
}