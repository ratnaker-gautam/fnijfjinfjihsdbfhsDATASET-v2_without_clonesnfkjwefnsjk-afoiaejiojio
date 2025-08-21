//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 5
#define MAX_VISITORS 10

typedef struct {
    char name[50];
    char description[200];
    int scareLevel; // 1 to 10
} Room;

typedef struct {
    char name[50];
    int courage; // 1 to 10
} Visitor;

Room rooms[MAX_ROOMS];
Visitor visitors[MAX_VISITORS];
int numVisitors = 0;

void initializeRooms() {
    strcpy(rooms[0].name, "Dark Hallway");
    strcpy(rooms[0].description, "A long, dark hallway with flickering lights.");
    rooms[0].scareLevel = 7;

    strcpy(rooms[1].name, "Ghost Room");
    strcpy(rooms[1].description, "A chilling room filled with ghostly apparitions.");
    rooms[1].scareLevel = 9;

    strcpy(rooms[2].name, "Spider Infestation");
    strcpy(rooms[2].description, "Large hairy spiders crawl on the walls.");
    rooms[2].scareLevel = 6;

    strcpy(rooms[3].name, "Zombie Den");
    strcpy(rooms[3].description, "Zombie figures groaning in the shadows.");
    rooms[3].scareLevel = 10;

    strcpy(rooms[4].name, "Vampire's Lair");
    strcpy(rooms[4].description, "Fangs and blood – the room is reminiscent of a haunted castle.");
    rooms[4].scareLevel = 8;
}

void addVisitor() {
    if (numVisitors >= MAX_VISITORS) {
        printf("Maximum number of visitors reached.\n");
        return;
    }

    printf("Enter your name: ");
    scanf("%s", visitors[numVisitors].name);
    visitors[numVisitors].courage = rand() % 10 + 1; // Courage between 1 and 10
    printf("Welcome, %s! Your courage level is %d.\n", visitors[numVisitors].name, visitors[numVisitors].courage);
    numVisitors++;
}

void exploreRoom(int visitorIndex) {
    int roomIndex = rand() % MAX_ROOMS; // Randomly select a room
    printf("You entered: %s\n", rooms[roomIndex].name);
    printf("Description: %s\n", rooms[roomIndex].description);
    
    if (visitors[visitorIndex].courage < rooms[roomIndex].scareLevel) {
        printf("Oh no! You got scared and ran away!\n");
    } else {
        printf("You bravely explored the room!\n");
    }
}

void startSimulation() {
    char choice;
    while (1) {
        printf("\n--- Haunted House Simulator ---\n");
        printf("1. Add Visitor\n");
        printf("2. Explore Room\n");
        printf("3. Exit\n");
        printf("Select an option: ");
        scanf(" %c", &choice);

        switch (choice) {
            case '1':
                addVisitor();
                break;
            case '2':
                if (numVisitors == 0) {
                    printf("No visitors available. Please add a visitor first.\n");
                } else {
                    int visitorIndex;
                    printf("Select a visitor (0 to %d): ", numVisitors - 1);
                    scanf("%d", &visitorIndex);
                    if (visitorIndex < 0 || visitorIndex >= numVisitors) {
                        printf("Invalid selection.\n");
                    } else {
                        exploreRoom(visitorIndex);
                    }
                }
                break;
            case '3':
                printf("Exiting the Haunted House Simulator. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }
}

int main() {
    srand(time(NULL));
    initializeRooms();
    startSimulation();
    return 0;
}