//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main() {
    int choice, spaceship, planet, result;
    int player_health, planet_health, attack_power, defense_power;
    char player_name[20];

    //Player Creation
    printf("Welcome to the Space Adventure!\n");
    printf("Please enter your name: ");
    scanf("%s", player_name);
    printf("Greetings %s, you are now a space adventurer!\n", player_name);

    //Spaceship Creation
    srand(time(0));
    spaceship = rand() % 10 + 1;
    printf("You have been assigned a spaceship with a power level of %d.\n", spaceship);

    //Planet Creation
    planet = rand() % 10 + 1;
    printf("You have discovered a planet with a power level of %d.\n", planet);

    //Battle System
    do {
        printf("Do you want to attack the planet? (y/n): ");
        scanf(" %c", &choice);

        if(choice == 'y' || choice == 'Y') {
            player_health = spaceship;
            planet_health = planet;

            attack_power = rand() % spaceship + 1;
            defense_power = rand() % planet + 1;

            result = attack_power - defense_power;

            if(result > 0) {
                planet_health -= result;
                printf("You attacked the planet and dealt %d damage!\n", result);
            } else if(result < 0) {
                player_health -= result;
                printf("The planet attacked you and dealt %d damage!\n", result);
            } else {
                printf("No damage was dealt.\n");
            }

            printf("Your health: %d\n", player_health);
            printf("Planet health: %d\n", planet_health);

            if(planet_health <= 0) {
                printf("You have conquered the planet!\n");
            } else if(player_health <= 0) {
                printf("You have been defeated by the planet.\n");
            }
        } else if(choice == 'n' || choice == 'N') {
            printf("You decided not to attack the planet.\n");
        } else {
            printf("Invalid input. Please try again.\n");
        }

    } while(planet_health > 0 && player_health > 0);

    return 0;
}