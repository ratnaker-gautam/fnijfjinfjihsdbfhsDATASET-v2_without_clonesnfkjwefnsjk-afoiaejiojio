//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 20

typedef struct Character {
    char name[MAX_NAME_LENGTH];
    int health;
    int strength;
    int intelligence;
} Character;

Character createCharacter() {
    Character character;
    character.health = 100;
    character.strength = rand() % 10 + 1;
    character.intelligence = rand() % 10 + 1;
    character.name[0] = '\0';
    return character;
}

void interactWithWorld(Character character) {
    printf("You are in a mystical forest. The sun shines upon your face, and the wind whispers secrets through the trees.\n");
    printf("What would you like to do? (e.g. explore, attack, cast spell)\n");
    char input[MAX_NAME_LENGTH];
    scanf("%s", input);

    if (strcmp(input, "explore") == 0) {
        exploreTheForest(character);
    } else if (strcmp(input, "attack") == 0) {
        attackTheTrees(character);
    } else if (strcmp(input, "cast spell") == 0) {
        castSpell(character);
    } else {
        printf("Invalid input. Please try again.\n");
    }
}

void exploreTheForest(Character character) {
    printf("You wander through the forest, admiring the beauty of the flora and fauna.\n");
    printf("You encounter a friendly creature who offers you a gift. Do you want to accept? (Y/N)\n");
    char answer;
    scanf(" %c", &answer);

    if (answer == 'Y') {
        character.health += 20;
        printf("You gratefully accept the gift and feel your health increase.\n");
    } else {
        printf("You decline the gift and continue exploring.\n");
    }
}

void attackTheTrees(Character character) {
    printf("You draw your weapon and attack the trees. They crumble to the ground, and you feel a sense of accomplishment.\n");
    character.strength++;
    printf("Your strength has increased. You are now ready to face any challenge.\n");
}

void castSpell(Character character) {
    printf("You summon your magical powers and cast a spell on the forest. The trees tremble, and the wind howls. You feel a powerful force within you.\n");
    character.intelligence++;
    printf("Your intelligence has increased. You are now able to cast more potent spells.\n");
}

int main() {
    Character character = createCharacter();
    interactWithWorld(character);

    return 0;
}