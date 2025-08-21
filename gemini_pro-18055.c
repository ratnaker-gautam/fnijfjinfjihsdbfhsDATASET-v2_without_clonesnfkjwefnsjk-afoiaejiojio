//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_NAME_LEN 20
#define MAX_DESC_LEN 200

typedef struct {
    char name[MAX_NAME_LEN];
    char desc[MAX_DESC_LEN];
    int health;
    int attack;
    int defense;
} character;

typedef struct {
    char name[MAX_NAME_LEN];
    char desc[MAX_DESC_LEN];
    int accessible;
    character* characters[10];
    int num_characters;
} location;

int main() {
    // Create the player character
    character player;
    strcpy(player.name, "Neon");
    strcpy(player.desc, "A lone hacker in the neon-lit streets of Cyberpunk City.");
    player.health = 100;
    player.attack = 10;
    player.defense = 5;

    // Create the locations
    location locations[3];
    strcpy(locations[0].name, "The Matrix");
    strcpy(locations[0].desc, "A vast and interconnected virtual reality.");
    locations[0].accessible = 1;
    strcpy(locations[1].name, "Cyberpunk City");
    strcpy(locations[1].desc, "A sprawling metropolis where technology and humanity collide.");
    locations[1].accessible = 0;
    strcpy(locations[2].name, "The Void");
    strcpy(locations[2].desc, "A mysterious and dangerous place beyond the reaches of the Matrix.");
    locations[2].accessible = 0;

    // Create the characters
    character characters[5];
    strcpy(characters[0].name, "Cypher");
    strcpy(characters[0].desc, "A hacker who betrayed the player in the Matrix.");
    characters[0].health = 50;
    characters[0].attack = 15;
    characters[0].defense = 10;
    strcpy(characters[1].name, "Trinity");
    strcpy(characters[1].desc, "A skilled martial artist and hacker.");
    characters[1].health = 100;
    characters[1].attack = 20;
    characters[1].defense = 15;
    strcpy(characters[2].name, "Morpheus");
    strcpy(characters[2].desc, "A wise and enigmatic guide.");
    characters[2].health = 150;
    characters[2].attack = 25;
    characters[2].defense = 20;
    strcpy(characters[3].name, "Agent Smith");
    strcpy(characters[3].desc, "A ruthless and relentless agent of the Matrix.");
    characters[3].health = 200;
    characters[3].attack = 30;
    characters[3].defense = 25;
    strcpy(characters[4].name, "Neo");
    strcpy(characters[4].desc, "A young man who has the potential to become the One.");
    characters[4].health = 100;
    characters[4].attack = 25;
    characters[4].defense = 15;

    // Add the characters to the locations
    locations[0].characters[0] = &characters[0];
    locations[0].num_characters = 1;
    locations[1].characters[0] = &characters[1];
    locations[1].characters[1] = &characters[2];
    locations[1].num_characters = 2;
    locations[2].characters[0] = &characters[3];
    locations[2].characters[1] = &characters[4];
    locations[2].num_characters = 2;

    // Start the game
    int playing = 1;
    while (playing) {
        // Display the player's current location
        printf("You are in: %s\n", locations[0].name);
        printf("%s\n", locations[0].desc);

        // Display the characters in the current location
        for (int i = 0; i < locations[0].num_characters; i++) {
            printf("%s: %s\n", locations[0].characters[i]->name, locations[0].characters[i]->desc);
        }

        // Get the player's input
        char input[100];
        printf("> ");
        scanf("%s", input);

        // Parse the player's input
        if (strcmp(input, "look") == 0) {
            // Look around the current location
            printf("%s\n", locations[0].desc);
        } else if (strcmp(input, "talk") == 0) {
            // Talk to a character in the current location
            char character_name[MAX_NAME_LEN];
            printf("Who do you want to talk to? ");
            scanf("%s", character_name);
            for (int i = 0; i < locations[0].num_characters; i++) {
                if (strcmp(character_name, locations[0].characters[i]->name) == 0) {
                    printf("%s: %s\n", locations[0].characters[i]->name, locations[0].characters[i]->desc);
                }
            }
        } else if (strcmp(input, "attack") == 0) {
            // Attack a character in the current location
            char character_name[MAX_NAME_LEN];
            printf("Who do you want to attack? ");
            scanf("%s", character_name);
            for (int i = 0; i < locations[0].num_characters; i++) {
                if (strcmp(character_name, locations[0].characters[i]->name) == 0) {
                    // Calculate the damage
                    int damage = player.attack - locations[0].characters[i]->defense;
                    if (damage < 0) {
                        damage = 0;
                    }

                    // Deal the damage to the character
                    locations[0].characters[i]->health -= damage;

                    // Check if the character is dead
                    if (locations[0].characters[i]->health <= 0) {
                        printf("%s has been defeated!\n", locations[0].characters[i]->name);
                        // Remove the character from the location
                        for (int j = i; j < locations[0].num_characters - 1; j++) {
                            locations[0].characters[j] = locations[0].characters[j + 1];
                        }
                        locations[0].num_characters--;
                    }
                }
            }
        } else if (strcmp(input, "move") == 0) {
            // Move to a new location
            char location_name[MAX_NAME_LEN];
            printf("Where do you want to go? ");
            scanf("%s", location_name);
            for (int i = 0; i < 3; i++) {
                if (strcmp(location_name, locations[i].name) == 0) {
                    locations[0] = locations[i];
                    break;
                }
            }
        } else if (strcmp(input, "quit") == 0) {
            // Quit the game
            playing = 0;
        }
    }

    return 0;
}