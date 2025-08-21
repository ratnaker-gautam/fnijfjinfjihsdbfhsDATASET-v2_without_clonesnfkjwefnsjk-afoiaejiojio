//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_GORE 5
#define NUM_SOULS 3

typedef struct Soul {
    char name[20];
    int health;
    int attack;
} Soul;

Soul souls[NUM_SOULS] = {
    {"Anya", 100, 20},
    {"Barnabus", 80, 15},
    {"Corvus", 60, 10}
};

void create_gore(int num) {
    for (int i = 0; i < num; i++) {
        printf("%c", 'a' + rand() % 26);
    }
}

void play_sound(char sound) {
    switch (sound) {
        case 'a':
            printf("Screech!");
            break;
        case 'b':
            printf("Groan!");
            break;
        case 'c':
            printf("Whimper!");
            break;
        default:
            printf("Silence!");
    }
}

int main() {
    srand(time(NULL));

    // Create the haunted house
    create_gore(NUM_GORE);

    // Spawn the souls
    for (int i = 0; i < NUM_SOULS; i++) {
        printf("%s has spawned!", souls[i].name);
        play_sound('a');
    }

    // Attack the souls
    for (int i = 0; i < NUM_SOULS; i++) {
         souls[i].health -= rand() % souls[i].attack;
        if (souls[i].health <= 0) {
            printf("%s has been slain!", souls[i].name);
            play_sound('b');
        } else {
            printf("%s is wounded!", souls[i].name);
            play_sound('c');
        }
    }

    // End the game
    printf("The haunted house has been defeated!");
    play_sound('a');

    return 0;
}