//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {

    time_t t = time(NULL);
    srand(t);

    int haunted_house_num = rand() % 5;
    switch (haunted_house_num) {
        case 0:
            printf("Welcome to the Haunted House of Doom!\n");
            break;
        case 1:
            printf("Prepare for a fright at the Bloodstained Manor.\n");
            break;
        case 2:
            printf("Enter the Twisted Tower of Terror.\n");
            break;
        case 3:
            printf("Beware of the wicked spirits in the Whispering Woods.\n");
            break;
        case 4:
            printf("Step into the Labyrinth of Lost Souls.\n");
            break;
    }

    int spooky_sound_num = rand() % 3;
    switch (spooky_sound_num) {
        case 0:
            printf("Sound of footsteps.\n");
            break;
        case 1:
            printf("Screaming.\n");
            break;
        case 2:
            printf("Whispering voices.\n");
            break;
    }

    int ghostly_encounter_num = rand() % 2;
    switch (ghostly_encounter_num) {
        case 0:
            printf("A ghostly figure appears.\n");
            break;
        case 1:
            printf("You hear voices chanting your name.\n");
            break;
    }

    return 0;
}