//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT 100
#define MAX_LOCATION_DESC 256

typedef struct {
    char description[MAX_LOCATION_DESC];
    int visited;
} Location;

typedef struct {
    char name[50];
    Location *current_location;
} Player;

void init_locations(Location locations[]) {
    strcpy(locations[0].description, "You are in a dark forest, trees whispering old secrets. A path leads north.");
    locations[0].visited = 0;

    strcpy(locations[1].description, "You stumble upon a tranquil lake. A cold breeze sends ripples across the water. Paths lead back south and east.");
    locations[1].visited = 0;

    strcpy(locations[2].description, "You're at the entrance of a cave, darkness engulfing it. You can go back west.");
    locations[2].visited = 0;

    strcpy(locations[3].description, "An eerie graveyard filled with mist. The path lies west or you can wander into the dark forest.");
    locations[3].visited = 0;
}

void describe_location(Player *player) {
    printf("\n%s\n", player->current_location->description);
    player->current_location->visited = 1;
}

void process_input(Player *player, char *input, Location locations[]) {
    if (strcmp(input, "look") == 0) {
        describe_location(player);
    } else if (strcmp(input, "north") == 0 && player->current_location == &locations[0]) {
        player->current_location = &locations[1];
        printf("\nYou walk north into a serene ambiance.\n");
    } else if (strcmp(input, "south") == 0 && player->current_location == &locations[1]) {
        player->current_location = &locations[0];
        printf("\nYou return south, back to the forest.\n");
    } else if (strcmp(input, "east") == 0 && player->current_location == &locations[1]) {
        player->current_location = &locations[3];
        printf("\nYou head east into a graveyard filled with whispers of the past.\n");
    } else if (strcmp(input, "west") == 0 && player->current_location == &locations[3]) {
        player->current_location = &locations[2];
        printf("\nYou venture west towards the ominous cave.\n");
    } else if (strcmp(input, "exit") == 0) {
        printf("\nYou chose to abandon the journey. Until next time...\n");
        exit(0);
    } else {
        printf("\nA cryptic response eludes your keen inquiry. Try again.\n");
    }
}

void game_loop(Player *player, Location locations[]) {
    char input[MAX_INPUT];
    printf("Welcome, traveler. Begin your adventure through the cryptic realms.\n");

    while (1) {
        printf("\nWhat will you do? ");
        fgets(input, MAX_INPUT, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline

        process_input(player, input, locations);
    }
}

int main() {
    Location locations[4];
    Player player;

    player.current_location = &locations[0];
    strcpy(player.name, "Seeker of Secrets");

    init_locations(locations);
    
    describe_location(&player);
    game_loop(&player, locations);

    return 0;
}