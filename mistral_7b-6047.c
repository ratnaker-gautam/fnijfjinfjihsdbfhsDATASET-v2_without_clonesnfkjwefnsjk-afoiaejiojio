//MISTRAL-7B DATASET v1.0 Category: Dice Roller ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FIVE_EYED_DRAGON 1
#define THREE_EYED_JACKAL 2
#define DOUBLE_SIX 3
#define LUCKY_SEVEN 4
#define BLOOD_RED_SEVEN 5
#define BLACK_JACK 6

typedef struct DiceRoll {
    int dice[6];
    int count;
} DiceRoll;

void roll_the_dice(DiceRoll *roll) {
    int i;

    roll->count = 0;

    for (i = 0; i < 6; i++) {
        roll->dice[i] = rand() % 7 + 1;
        if (roll->dice[i] == FIVE_EYED_DRAGON) {
            roll->dice[i] = rand() % 7 + 1; // Reroll a Five-Eyed Dragon
        }
        roll->count++;
    }
}

void print_the_roll(const DiceRoll *roll) {
    int i;

    for (i = 0; i < roll->count; i++) {
        switch (roll->dice[i]) {
            case FIVE_EYED_DRAGON:
                printf("Five-Eyed Dragon\n");
                break;
            case THREE_EYED_JACKAL:
                printf("Three-Eyed Jackal\n");
                break;
            case DOUBLE_SIX:
                printf("Double Six\n");
                break;
            case LUCKY_SEVEN:
                printf("Lucky Seven\n");
                break;
            case BLOOD_RED_SEVEN:
                printf("Blood-Red Seven\n");
                break;
            case BLACK_JACK:
                printf("Black Jack\n");
                break;
            default:
                printf("Rolled a %d\n", roll->dice[i]);
                break;
        }
    }
}

int main(void) {
    DiceRoll roll;

    srand(time(NULL));

    roll_the_dice(&roll);
    print_the_roll(&roll);

    return EXIT_SUCCESS;
}

/*
*  In the land of the cryptic and the arcane,
*  where the sun hides behind the shroud of mystery,
*  lies a game of chance, a game of dice,
*  where the roll of the bones can bring wealth, or curse.
*
*  Come, traveler, join me in this enchanting quest,
*  and let us see what the dice shall bestow upon us.
*
*  In the name of FIVE-EYED DRAGON, THREE-EYED JACKAL,
*  DOUBLE-SIX, LUCKY-SEVEN, BLOOD-RED-SEVEN, and BLACK-JACK,
*  I call upon the ancient and mystical power,
*  to grant us a roll of the dice most auspicious.
*
*  Roll, oh dice, and show us your might,
*  reveal the secrets hidden within your numbers,
*  may the outcome bring us fortune, or may it be our downfall,
*  for in this land of the arcane, the game of dice is the ultimate test.
*/