//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PLAYERS 4
#define MAX_ROOMS 5
#define ROOM_NAME_LEN 20

typedef struct {
    char name[ROOM_NAME_LEN];
    char description[100];
} Room;

typedef struct {
    char name[30];
    int currentRoom;
} Player;

void initializeRooms(Room rooms[]) {
    strcpy(rooms[0].name, "Entrance");
    strcpy(rooms[0].description, "You are at the entrance of the haunted house. It looks spooky...");

    strcpy(rooms[1].name, "Living Room");
    strcpy(rooms[1].description, "You enter a large living room filled with cobwebs. A chandelier hangs from the ceiling.");

    strcpy(rooms[2].name, "Kitchen");
    strcpy(rooms[2].description, "The kitchen smells musty. There are old pots on the stove.");

    strcpy(rooms[3].name, "Library");
    strcpy(rooms[3].description, "You find yourself in a dim library filled with old books. A ghostly figure is reading...");

    strcpy(rooms[4].name, "Basement");
    strcpy(rooms[4].description, "It's dark in here. You hear weird noises coming from the shadows.");
}

void printRoomDescription(Room room) {
    printf("\n--- %s ---\n", room.name);
    printf("%s\n", room.description);
}

void displayPlayerStatus(Player players[], int playerCount) {
    printf("\nPlayers in the game:\n");
    for (int i = 0; i < playerCount; i++) {
        printf("- %s is in the %s\n", players[i].name, players[i].currentRoom);
    }
}

int main() {
    Room rooms[MAX_ROOMS];
    Player players[MAX_PLAYERS];
    int playerCount = 0;

    initializeRooms(rooms);

    printf("Welcome to the Haunted House Simulator!\n");
    printf("Enter the number of players (1-%d): ", MAX_PLAYERS);
    scanf("%d", &playerCount);
    getchar();  // Consume leftover newline

    if (playerCount < 1 || playerCount > MAX_PLAYERS) {
        printf("Invalid number of players.\n");
        return 1;
    }

    for (int i = 0; i < playerCount; i++) {
        printf("Enter name for Player %d: ", i + 1);
        fgets(players[i].name, sizeof(players[i].name), stdin);
        players[i].name[strcspn(players[i].name, "\n")] = 0; // Remove newline
        players[i].currentRoom = 0;  // Start in the entrance room
    }
    
    char command[50];

    while (1) {
        displayPlayerStatus(players, playerCount);
        printf("\nCommands: explore <room>, exit\n");
        printf("Player control (type your command): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline

        if (strcmp(command, "exit") == 0) {
            printf("Exiting the game. Goodbye!\n");
            break;
        } else if (strncmp(command, "explore", 7) == 0) {
            char roomCommand[50];
            sscanf(command + 8, "%s", roomCommand);
            int roomIndex = -1;

            for (int i = 0; i < MAX_ROOMS; i++) {
                if (strcmp(roomCommand, rooms[i].name) == 0) {
                    roomIndex = i;
                }
            }

            if (roomIndex != -1) {
                for (int i = 0; i < playerCount; i++) {
                    players[i].currentRoom = roomIndex;
                    printRoomDescription(rooms[roomIndex]);
                }
            } else {
                printf("Room not found!\n");
            }
        } else {
            printf("Invalid command! Please try again.\n");
        }
        sleep(1);
    }

    return 0;
}