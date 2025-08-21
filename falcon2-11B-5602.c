//Falcon2-11B DATASET v1.0 Category: Haunted House Simulator ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_VISITORS 100

typedef struct {
    int room;
    int visitors;
} Room;

typedef struct {
    int room;
    int visitors;
} Visitor;

void moveGhost(Room* ghostRoom, Room* visitorRoom, Visitor* visitor) {
    // Check if the ghost is in the same room as the visitor
    if (ghostRoom->room == visitorRoom->room) {
        printf("The ghost has scared the visitor!\n");
        return;
    }
    
    // Randomly move the ghost to a different room
    int newRoom = (rand() % MAX_ROOMS);
    ghostRoom->room = newRoom;
    
    // Check if the visitor is in the same room as the ghost
    if (visitorRoom->room == ghostRoom->room) {
        printf("The ghost has scared the visitor!\n");
        return;
    }
    
    // Randomly move the visitor to a different room
    newRoom = (rand() % MAX_ROOMS);
    visitorRoom->room = newRoom;
}

void moveVisitors(Room* rooms, Visitor* visitors, int numVisitors) {
    for (int i = 0; i < numVisitors; i++) {
        Visitor* visitor = &visitors[i];
        
        // Check if the visitor is in the same room as the ghost
        if (visitor->room == rooms[0].room) {
            printf("The ghost has scared the visitor!\n");
            continue;
        }
        
        // Randomly move the visitor to a different room
        int newRoom = (rand() % MAX_ROOMS);
        visitor->room = newRoom;
    }
}

int main() {
    // Initialize the rooms
    Room rooms[MAX_ROOMS];
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room = i;
        rooms[i].visitors = 0;
    }
    
    // Initialize the ghost
    Room ghostRoom;
    ghostRoom.room = rand() % MAX_ROOMS;
    
    // Initialize the visitors
    Visitor visitors[MAX_VISITORS];
    for (int i = 0; i < MAX_VISITORS; i++) {
        visitors[i].room = rand() % MAX_ROOMS;
        visitors[i].visitors = 0;
    }
    
    // Main loop
    int numGhosts = 0;
    int numVisitors = 0;
    while (1) {
        // Move the ghost
        moveGhost(&ghostRoom, &rooms[ghostRoom.room], &visitors[numGhosts]);
        
        // Move the visitors
        moveVisitors(rooms, visitors, numVisitors);
        
        // Check if the ghost is scared
        if (ghostRoom.visitors > 0) {
            numGhosts++;
        }
        
        // Check if the visitors are scared
        for (int i = 0; i < numVisitors; i++) {
            Visitor* visitor = &visitors[i];
            if (visitor->visitors > 0) {
                numVisitors++;
            }
        }
        
        // Check if the visitors are all scared
        if (numVisitors == MAX_VISITORS) {
            printf("All visitors have been scared by the ghost!\n");
            break;
        }
    }
    
    return 0;
}