//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 5
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    int points;
} Player;

typedef struct {
    char description[100];
    char ghostName[30];
    int pointsReward;
} Room;

void initializeRooms(Room rooms[]) {
    // Fill the rooms with charming descriptions and ghostly names
    strcpy(rooms[0].description, "A spooky but friendly library filled with flying books.");
    strcpy(rooms[0].ghostName, "Bookish Bob");
    rooms[0].pointsReward = 5;

    strcpy(rooms[1].description, "A bright kitchen where ghosts make delicious cookies.");
    strcpy(rooms[1].ghostName, "Chef Casper");
    rooms[1].pointsReward = 10;

    strcpy(rooms[2].description, "A cheerful garden with dancing flowers and giggling ghosts.");
    strcpy(rooms[2].ghostName, "Dancing Daisy");
    rooms[2].pointsReward = 7;

    strcpy(rooms[3].description, "An art studio where ghosts paint rainbows and butterflies.");
    strcpy(rooms[3].ghostName, "Artistic Annie");
    rooms[3].pointsReward = 8;

    strcpy(rooms[4].description, "A cozy living room with a warm fire and singing spirits.");
    strcpy(rooms[4].ghostName, "Singing Sam");
    rooms[4].pointsReward = 12;
}

void exploreRoom(Player *player, Room room) {
    printf("\nWelcome to the room: %s\n", room.description);
    printf("You have met the friendly ghost: %s!\n", room.ghostName);
    printf("You received %d points for the warm encounter!\n", room.pointsReward);
    player->points += room.pointsReward;
}

void displayPlayerStatus(Player player) {
    printf("\n%s, you have gathered %d points in your adventure!\n", player.name, player.points);
}

int main() {
    Player player;
    Room rooms[MAX_ROOMS];
    int roomIndex, continueExploring;

    // Seed the random number generator
    srand(time(NULL));

    printf("Welcome to the Cheerful Haunted House Simulator!\n");
    printf("What is your name, brave explorer? ");
    fgets(player.name, MAX_NAME_LENGTH, stdin);
    player.name[strcspn(player.name, "\n")] = 0; // Remove newline character
    player.points = 0;

    initializeRooms(rooms);

    do {
        roomIndex = rand() % MAX_ROOMS; // Choose a random room
        exploreRoom(&player, rooms[roomIndex]);

        displayPlayerStatus(player);

        printf("Do you want to explore another room? (1 for yes, 0 for no): ");
        scanf("%d", &continueExploring);
        while(getchar() != '\n'); // Clear the input buffer

    } while (continueExploring);

    printf("\nThank you for playing, %s! You collected a total of %d points!\n", player.name, player.points);
    printf("Until next time in the Merry Haunted House! Goodbye!\n");

    return 0;
}