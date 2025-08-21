//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_PLAYERS 4
#define MAX_ROOMS 5
#define ROOM_NAME_LENGTH 30
#define MAX_ACTION_LENGTH 50

typedef struct {
    char name[ROOM_NAME_LENGTH];
    char description[100];
    int players[MAX_PLAYERS];
    int playerCount;
} Room;

Room rooms[MAX_ROOMS];
int roomCount = 0;

pthread_mutex_t mutex;

// Function prototypes
void* playerAction(void* arg);
void initRooms();
void displayRoom(Room room);
int findAvailableRoomIndex();

int main() {
    pthread_t players[MAX_PLAYERS];
    char playerName[20];
    int playerIndex[MAX_PLAYERS];

    initRooms();
    pthread_mutex_init(&mutex, NULL);

    printf("Welcome to the Haunted House Simulator!\n");

    for (int i = 0; i < MAX_PLAYERS; i++) {
        printf("Enter name for Player %d: ", i + 1);
        scanf("%s", playerName);
        playerIndex[i] = i;
        pthread_create(&players[i], NULL, playerAction, (void*)&playerIndex[i]);
    }

    for (int i = 0; i < MAX_PLAYERS; i++) {
        pthread_join(players[i], NULL);
    }

    pthread_mutex_destroy(&mutex);
    return 0;
}

void initRooms() {
    strcpy(rooms[0].name, "Entrance Hall");
    strcpy(rooms[0].description, "A dark and spooky hall filled with cobwebs.");

    strcpy(rooms[1].name, "Library");
    strcpy(rooms[1].description, "Shelves filled with dusty books and whispers of ancient knowledge.");

    strcpy(rooms[2].name, "Ghost Room");
    strcpy(rooms[2].description, "A room where the ghosts gather. Beware!");

    strcpy(rooms[3].name, "Potion Chamber");
    strcpy(rooms[3].description, "Bubbling potions surrounding you, magic is in the air.");

    strcpy(rooms[4].name, "Treasure Room");
    strcpy(rooms[4].description, "A room filled with gleaming gold and jewels, but watch your back!");
    roomCount = 5;
}

void displayRoom(Room room) {
    printf("\nYou are in the %s\n", room.name);
    printf("%s\n", room.description);
    printf("Players here: ");
    for (int i = 0; i < room.playerCount; i++) {
        printf("Player %d ", room.players[i] + 1);
    }
    printf("\n");
}

void* playerAction(void* arg) {
    int index = *((int*)arg);
    int roomIndex = findAvailableRoomIndex();
    Room* currentRoom;

    pthread_mutex_lock(&mutex);
    currentRoom = &rooms[roomIndex];
    currentRoom->players[currentRoom->playerCount++] = index;

    printf("Player %d enters the %s\n", index + 1, currentRoom->name);
    displayRoom(*currentRoom);
    pthread_mutex_unlock(&mutex);

    char action[MAX_ACTION_LENGTH];
    while (1) {
        printf("Player %d, what do you want to do in the %s (Type 'exit' to leave)? ", index + 1, currentRoom->name);
        scanf("%s", action);
        if (strcmp(action, "exit") == 0) {
            printf("Player %d leaves the %s.\n", index + 1, currentRoom->name);
            break;
        } else {
            printf("Player %d performs action: %s\n", index + 1, action);
        }
    }

    pthread_mutex_lock(&mutex);
    currentRoom->playerCount--;
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int findAvailableRoomIndex() {
    for (int i = 0; i < roomCount; i++) {
        if (rooms[i].playerCount < MAX_PLAYERS) {
            return i;
        }
    }
    return 0; // default to the first room, should not happen with proper logic
}