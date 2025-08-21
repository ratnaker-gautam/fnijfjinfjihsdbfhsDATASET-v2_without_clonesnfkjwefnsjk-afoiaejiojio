//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
    char name[20];
    int age;
    float haunt_rating;
} Ghost;

Ghost ghosts[MAX_GHOULS] = {
    {"Annabelle", 23, 4.5},
    {"The Babbling Ghost", 19, 3.2},
    {"The Crimson Countess", 32, 2.8},
    {"The Dancing Phantom", 16, 4.2},
    {"The Poltergeist", 21, 3.5}
};

int main() {

    int i, j, num_ghosts = 0;
    time_t t = time(NULL);

    // Generate a random number of ghosts
    num_ghosts = rand() % MAX_GHOULS + 1;

    // Create a haunted house
    int house_num = rand() % 1000 + 1;

    // Print the haunted house number
    printf("The haunted house number is: %d\n", house_num);

    // Print the ghosts
    for (i = 0; i < num_ghosts; i++) {
        printf("Name: %s, Age: %d, Haunt Rating: %.2f\n", ghosts[i].name, ghosts[i].age, ghosts[i].haunt_rating);
    }

    // Do something spooky
    switch (rand() % 3) {
        case 0:
            printf("You hear a disembodied voice whispering your name.\n");
            break;
        case 1:
            printf("A cold wind blows through the house, and the hairs on your neck stand on end.\n");
            break;
        case 2:
            printf("You see a ghostly figure moving through the halls.\n");
            break;
    }

    // Wait for a while
    sleep(rand() % 5);

    // Print a goodbye message
    printf("Thank you for visiting the haunted house. Come back soon.\n");

    return 0;
}