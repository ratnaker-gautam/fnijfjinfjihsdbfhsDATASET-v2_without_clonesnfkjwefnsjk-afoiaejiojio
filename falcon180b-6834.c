//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void intro(void);
void create_universe(void);
void explore_universe(void);
void encounter_alien(int);

int main(void) {
    srand(time(0));
    intro();
    create_universe();
    explore_universe();
    return 0;
}

void intro(void) {
    printf("In the year 2156, humanity has ventured into the depths of space.\n");
    printf("You are Captain %s, commander of the starship Odyssey.\n", "John");
    printf("Your mission: to explore the universe and seek out new life forms.\n\n");
}

void create_universe(void) {
    int galaxies = rand() % 10 + 1;
    int stars = rand() % 1000 + 1;
    int planets = rand() % 100 + 1;

    printf("The universe has been created with %d galaxies, %d stars, and %d planets.\n", galaxies, stars, planets);
}

void explore_universe(void) {
    int event = rand() % 3;

    switch(event) {
        case 0:
            printf("As you traverse through the cosmos, you witness a breathtaking nebula.\n");
            break;
        case 1:
            printf("You encounter a rogue asteroid field. Your skilled navigation saves the day.\n");
            break;
        case 2:
            encounter_alien(rand() % 5 + 1);
            break;
    }
}

void encounter_alien(int alien_type) {
    switch(alien_type) {
        case 1:
            printf("You meet a friendly alien race known as the Zorgons. They share their advanced technology with you.\n");
            break;
        case 2:
            printf("The vicious G'thorgs attack your ship! You manage to fend them off with your superior firepower.\n");
            break;
        case 3:
            printf("You communicate with the telepathic beings of planet Xy'lor. They reveal secrets of the universe to you.\n");
            break;
        case 4:
            printf("A mysterious alien vessel approaches. It scans your ship and then disappears into warp speed.\n");
            break;
        case 5:
            printf("You discover an ancient alien artifact floating in space. It grants your ship incredible new abilities.\n");
            break;
    }
}