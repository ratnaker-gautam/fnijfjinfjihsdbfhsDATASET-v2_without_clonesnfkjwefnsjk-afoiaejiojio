//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define BUFFER_SIZE 256

typedef struct {
    char name[BUFFER_SIZE];
    char description[BUFFER_SIZE];
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int currentRoom;
    int visited[MAX_ROOMS];
} House;

void initializeHouse(House *house) {
    strcpy(house->rooms[0].name, "Living Room");
    strcpy(house->rooms[0].description, "A dark, dusty living room filled with cobwebs.");
    
    strcpy(house->rooms[1].name, "Kitchen");
    strcpy(house->rooms[1].description, "A cold kitchen with an eerie silence. Something seems off.");

    strcpy(house->rooms[2].name, "Basement");
    strcpy(house->rooms[2].description, "It's damp and smells of something rotten. Don't look back!");

    strcpy(house->rooms[3].name, "Attic");
    strcpy(house->rooms[3].description, "You can hear whispers. Is someone up there?");

    strcpy(house->rooms[4].name, "Bathroom");
    strcpy(house->rooms[4].description, "The mirror is foggy, and you can almost see a reflection that isn't yours!");

    house->currentRoom = 0;
    memset(house->visited, 0, sizeof(house->visited));
}

void displayRoom(House *house) {
    printf("\nYou are in the %s.\n", house->rooms[house->currentRoom].name);
    printf("%s\n", house->rooms[house->currentRoom].description);
    house->visited[house->currentRoom] = 1;
}

void randomEvent() {
    int event = rand() % 5;
    switch (event) {
        case 0:
            printf("A ghostly figure passes through the wall! You're not alone.\n");
            break;
        case 1:
            printf("You hear a low whisper, but can't make out the words...\n");
            break;
        case 2:
            printf("The door slams shut behind you! Panic sets in...\n");
            break;
        case 3:
            printf("A shadow moves in the corner of your eye. Was it real?\n");
            break;
        case 4:
            printf("You sense a chill run down your spine; there's something watching you.\n");
            break;
    }
}

void moveToRoom(House *house) {
    int roomNumber;
    printf("Where would you like to go? (0: Living Room, 1: Kitchen, 2: Basement, 3: Attic, 4: Bathroom): ");
    scanf("%d", &roomNumber);

    if (roomNumber < 0 || roomNumber >= MAX_ROOMS) {
        printf("Invalid choice. Try to focus. Remember, it's just a game...\n");
        return;
    }

    house->currentRoom = roomNumber;
    displayRoom(house);
    randomEvent();
}

void playGame(House *house) {
    char choice[BUFFER_SIZE];
    while(1) {
        moveToRoom(house);
        printf("Do you want to continue exploring? (yes/no): ");
        scanf("%s", choice);
        if (strcmp(choice, "no") == 0) {
            printf("You choose to escape this madness. Good choice...?\n");
            break;
        } else if (strcmp(choice, "yes") != 0) {
            printf("Your indecisiveness might be your downfall. Please answer with 'yes' or 'no'...\n");
        }
    }
}

int main() {
    srand(time(NULL));
    House hauntedHouse;
    initializeHouse(&hauntedHouse);
    printf("Welcome to the Haunted House Simulator. Brace yourself...\n");
    displayRoom(&hauntedHouse);
    randomEvent();
    playGame(&hauntedHouse);

    return 0;
}