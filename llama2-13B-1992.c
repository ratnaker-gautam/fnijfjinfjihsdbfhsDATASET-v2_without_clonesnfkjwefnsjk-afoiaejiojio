//LLAMA2-13B DATASET v1.0 Category: Game ; Style: imaginative
// Imaginary World Adventure Game

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NAME_LENGTH 20
#define MAX_SENTENCE_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char sentence[MAX_SENTENCE_LENGTH];
} adventurer_t;

adventurer_t adventurer;

void init_adventurer(void) {
    strcpy(adventurer.name, "Eilif the Brave");
    strcpy(adventurer.sentence, "I am on a quest to find the legendary Sword of Light!");
}

void move_north(void) {
    if (strcmp(adventurer.sentence, "I am on a quest to find the legendary Sword of Light!") == 0) {
        strcpy(adventurer.sentence, "As I venture further into the frozen tundra, I come across a group of goblins!");
    } else {
        strcpy(adventurer.sentence, "The icy winds howl as I journey deeper into the frozen wilderness.");
    }
}

void move_south(void) {
    if (strcmp(adventurer.sentence, "The icy winds howl as I journey deeper into the frozen wilderness.") == 0) {
        strcpy(adventurer.sentence, "As I descend into the heart of the mystical forest, the trees grow taller and the creatures grow wilder!");
    } else {
        strcpy(adventurer.sentence, "The sun beats down upon my back as I make my way through the scorching desert sands.");
    }
}

void move_east(void) {
    if (strcmp(adventurer.sentence, "The sun beats down upon my back as I make my way through the scorching desert sands.") == 0) {
        strcpy(adventurer.sentence, "Ahead of me lies a vast mountain range, the peaks reaching for the sky like jagged teeth!");
    } else {
        strcpy(adventurer.sentence, "The ocean waves crash against the shore as I stand on the precipice of a new adventure.");
    }
}

void move_west(void) {
    if (strcmp(adventurer.sentence, "The ocean waves crash against the shore as I stand on the precipice of a new adventure.") == 0) {
        strcpy(adventurer.sentence, "As I venture deeper into the dark and mysterious swamp, the mist swirls around me like a living entity!");
    } else {
        strcpy(adventurer.sentence, "The trees tower above me, their leaves rustling in the gentle breeze like a chorus of whispers.");
    }
}

int main(void) {
    init_adventurer();

    while (1) {
        printf("You are %s%s%s\n", adventurer.name, adventurer.sentence, adventurer.sentence);

        int direction = getchar();

        if (direction == 'n') {
            move_north();
        } else if (direction == 's') {
            move_south();
        } else if (direction == 'e') {
            move_east();
        } else if (direction == 'w') {
            move_west();
        } else {
            break;
        }
    }

    return 0;
}