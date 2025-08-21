//Falcon2-11B DATASET v1.0 Category: Automated Fortune Teller ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    int choice = 0;
    int i = 0;
    char name[50];
    char fortune[500];

    // prompt user for their name
    printf("Please enter your name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = 0;

    // prompt user for their fortune
    printf("Please enter your fortune: ");
    fgets(fortune, sizeof(fortune), stdin);
    fortune[strcspn(fortune, "\n")] = 0;

    // create a random number between 0 and 9
    srand(time(0));
    int random = rand() % 10;

    // generate the fortune based on the random number
    if (random == 0) {
        strcpy(fortune, "You will find love today");
    } else if (random == 1) {
        strcpy(fortune, "Your luck is about to change");
    } else if (random == 2) {
        strcpy(fortune, "You will find a four-leaf clover");
    } else if (random == 3) {
        strcpy(fortune, "You will win the lottery");
    } else if (random == 4) {
        strcpy(fortune, "You will meet your soulmate");
    } else if (random == 5) {
        strcpy(fortune, "Your wish will come true");
    } else if (random == 6) {
        strcpy(fortune, "You will have a successful day");
    } else if (random == 7) {
        strcpy(fortune, "You will have good health");
    } else if (random == 8) {
        strcpy(fortune, "You will receive a promotion");
    } else if (random == 9) {
        strcpy(fortune, "You will have a happy and prosperous life");
    } else {
        strcpy(fortune, "Something good is coming your way");
    }

    // print out the user's name and their fortune
    printf("Hello %s!\n", name);
    printf("Your fortune is: %s\n", fortune);

    return 0;
}