//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Character {
    char name[20];
    char role[20];
    char fate[50];
} Character;

void declareLove(Character *lover1, Character *lover2) {
    printf("%s: Oh, my dear %s, my heart doth long for thee!\n", lover1->name, lover2->name);
    printf("%s: And I, %s, am thine forever, though the world may conspire against us!\n\n", lover2->name, lover1->name);
}

void shareFate(Character *char1, Character *char2, const char *sharedFate) {
    strcpy(char1->fate, sharedFate);
    strcpy(char2->fate, sharedFate);
    printf("%s and %s shall meet their fate: %s\n\n", char1->name, char2->name, sharedFate);
}

void tragicEnd(Character *char1, Character *char2) {
    printf("In a twist of fate, %s and %s learned that love was never meant to be...\n", char1->name, char2->name);
    printf("They both succumbed to their tragic fate: %s\n\n", char1->fate);
}

int main() {
    Character romeo;
    Character juliet;

    // Setup characters
    strcpy(romeo.name, "Romeo");
    strcpy(romeo.role, "Lover");
    strcpy(juliet.name, "Juliet");
    strcpy(juliet.role, "Lover");

    printf("In fair Verona, where we lay our scene...\n\n");

    // Act 1: The Meeting
    printf("..........................ACT I..........................\n\n");
    declareLove(&romeo, &juliet);

    // Act 2: The Forbidden Love
    printf("..........................ACT II..........................\n\n");
    printf("Alas! Families feud, and love is forbidden.\n");
    printf("%s: To love thee is to defy my family!\n", romeo.name);
    printf("%s: And yet I would brave a thousand battles for your heart!\n\n", juliet.name);

    // Act 3: Secret Plans
    printf("..........................ACT III..........................\n\n");
    printf("They devised a secret plan to unite their fates...\n");
    shareFate(&romeo, &juliet, "Tragic Love");

    // Act 4: The Misunderstanding
    printf("..........................ACT IV..........................\n\n");
    printf("But fate is a trickster, and deception soon follows.\n");
    printf("A potion miscommunicated leads to unforeseen tragedy.\n");
    printf("%s: Thou art gone! No, not this...\n", romeo.name);
    printf("%s: I cannot wake! Darkness, come!\n\n", juliet.name);

    // Act 5: The Tragedy
    printf("..........................ACT V..........................\n\n");
    tragicEnd(&romeo, &juliet);

    // Epilogue
    printf("And thus, their families united in sorrow, sworn to end their feud...\n");
    printf("Love's true power revealed, but only through their tragic end.\n\n");

    return 0;
}