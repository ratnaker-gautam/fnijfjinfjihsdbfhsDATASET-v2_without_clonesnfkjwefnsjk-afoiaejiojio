//GPT-4o-mini DATASET v1.0 Category: Game ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT 100
#define MAX_ENCOUNTERS 5

typedef struct {
    char description[256];
    int difficulty;
} Encounter;

void display_intro() {
    printf("***********************************\n");
    printf("*        Welcome to NeoCity!      *\n");
    printf("* A Cyberpunk Adventure Game      *\n");
    printf("***********************************\n");
    printf("In this dystopian world, you navigate the neon-lit streets, facing challenges.\n");
    printf("Can you survive and escape the city? Type 'exit' to quit.\n\n");
}

void create_encounters(Encounter encounters[MAX_ENCOUNTERS]) {
    strcpy(encounters[0].description, "A group of cybernetic street thugs blocks your way.");
    encounters[0].difficulty = 3;  
    strcpy(encounters[1].description, "A rogue AI offers you a deal. Trust it?");
    encounters[1].difficulty = 2;  
    strcpy(encounters[2].description, "A security drone scans the area.");
    encounters[2].difficulty = 4;  
    strcpy(encounters[3].description, "An underground hacker wants your help.");
    encounters[3].difficulty = 2;  
    strcpy(encounters[4].description, "You encounter a cyborg who wants a rematch.");
    encounters[4].difficulty = 5;  
}

void encounter_resolution(Encounter encounter, int *health) {
    printf("Encounter: %s\n", encounter.description);
    printf("Difficulty level: %d\n", encounter.difficulty);
    
    char choice[MAX_INPUT];
    printf("Do you want to (fight/flee) or (negotiate)? ");
    fgets(choice, MAX_INPUT, stdin);
    choice[strcspn(choice, "\n")] = 0;

    if (strcmp(choice, "fight") == 0) {
        int result = rand() % 10 + 1;
        if (result > encounter.difficulty) {
            printf("You fought bravely and overcame the challenge!\n");
        } else {
            *health -= 10;
            printf("You lost the fight! Health is now %d.\n", *health);
        }
    } else if (strcmp(choice, "flee") == 0) {
        printf("You fled successfully!\n");
    } else if (strcmp(choice, "negotiate") == 0) {
        printf("You attempted to negotiate...\n");
        if (rand() % 2 == 0) {
            printf("Negotiation successful! You gain intel.\n");
        } else {
            *health -= 5;
            printf("The negotiation failed! Health is now %d.\n", *health);
        }
    } else {
        printf("Invalid choice! No action taken.\n");
    }
}

int main() {
    srand(time(NULL));
    char input[MAX_INPUT];
    int health = 100;
    Encounter encounters[MAX_ENCOUNTERS];
    
    display_intro();
    create_encounters(encounters);

    while (health > 0) {
        printf("You are in a dark alley. Health: %d\n", health);
        printf("Press 'enter' to continue or type 'exit' to quit: ");
        fgets(input, MAX_INPUT, stdin);
        
        if (strcmp(input, "exit\n") == 0) {
            printf("Exiting the game. Stay safe in NeoCity!\n");
            break;
        }

        int encounter_idx = rand() % MAX_ENCOUNTERS;
        encounter_resolution(encounters[encounter_idx], &health);

        if (health <= 0) {
            printf("You have succumbed to the dangers of NeoCity. Game Over.\n");
        }
    }

    return 0;
}