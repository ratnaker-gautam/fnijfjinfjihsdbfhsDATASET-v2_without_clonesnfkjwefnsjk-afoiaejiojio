//GPT-4o-mini DATASET v1.0 Category: Elevator Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FLOORS 10
#define MAX_PASSENGERS 5
#define MAX_CONTENT_LENGTH 50

typedef struct {
    char name[MAX_CONTENT_LENGTH];
    char floorDescription[MAX_CONTENT_LENGTH];
} Entity;

typedef struct {
    int currentFloor;
    int destinationFloor;
    int totalPassengers;
    Entity passengers[MAX_PASSENGERS];
} Elevator;

void initEntities(Entity *entities) {
    strcpy(entities[0].name, "Dream Weaver");
    strcpy(entities[0].floorDescription, "A shimmering room of woven dreams.");
    
    strcpy(entities[1].name, "Time Traveler");
    strcpy(entities[1].floorDescription, "A vast library of lost time.");
    
    strcpy(entities[2].name, "Whimsical Painter");
    strcpy(entities[2].floorDescription, "A canvas where colors whisper secrets.");
    
    strcpy(entities[3].name, "Echo");
    strcpy(entities[3].floorDescription, "A chamber where sounds dance in circles.");
    
    strcpy(entities[4].name, "Luminous Phoenix");
    strcpy(entities[4].floorDescription, "A sanctuary of vibrant flames and rebirth.");
    
    strcpy(entities[5].name, "Sorrowful Cloud");
    strcpy(entities[5].floorDescription, "A hazy room filled with forgotten tears.");
    
    strcpy(entities[6].name, "Dancing Shadows");
    strcpy(entities[6].floorDescription, "A ballroom of silhouettes spinning in melody.");
    
    strcpy(entities[7].name, "Forgotten Sunlight");
    strcpy(entities[7].floorDescription, "A dreamlike glade basking in surreal rays.");
    
    strcpy(entities[8].name, "Jester of Fates");
    strcpy(entities[8].floorDescription, "A carnival of chaotic choices.");
    
    strcpy(entities[9].name, "Whispering Winds");
    strcpy(entities[9].floorDescription, "An ethereal space filled with gentle murmurs.");
}

void displayFloorDescription(Elevator *elevator, Entity *entities) {
    printf("You're on floor %d: %s\n", elevator->currentFloor + 1, entities[elevator->currentFloor].floorDescription);
}

void enterElevator(Elevator *elevator, Entity *entities) {
    printf("The elevator gently creaks open.\n");
    
    if (elevator->totalPassengers < MAX_PASSENGERS) {
        strcpy(elevator->passengers[elevator->totalPassengers].name, entities[rand() % MAX_FLOORS].name);
        elevator->totalPassengers++;
        printf("%s enters the elevator, carrying the scent of mystery.\n", elevator->passengers[elevator->totalPassengers - 1].name);
    } else {
        printf("The elevator is full, shattering shards of disappointment.\n");
    }
}

void moveElevator(Elevator *elevator) {
    if (elevator->currentFloor < elevator->destinationFloor) {
        elevator->currentFloor++;
        printf("The elevator lifts up in an elegant pirouette.\n");
    } else if (elevator->currentFloor > elevator->destinationFloor) {
        elevator->currentFloor--;
        printf("The elevator sinks down like a fallen leaf.\n");
    }
}

void alightElevator(Elevator *elevator) {
    if (elevator->totalPassengers > 0) {
        printf("%s steps out into a new dimension.\n", elevator->passengers[elevator->totalPassengers - 1].name);
        elevator->totalPassengers--;
    } else {
        printf("No one is waiting for departure, just a breath of silence.\n");
    }
}

int main() {
    srand(time(NULL));

    Elevator elevator = { .currentFloor = 0, .destinationFloor = 0, .totalPassengers = 0 };
    Entity entities[MAX_FLOORS];
    
    initEntities(entities);

    printf("Welcome to the Surreal Elevator of Dreams.\n");

    while (1) {
        displayFloorDescription(&elevator, entities);

        printf("Choose a destination floor (1 to %d) or 0 to exit: ", MAX_FLOORS);
        int choice;
        scanf("%d", &choice);
 
        if (choice == 0) {
            printf("The elevator whispers goodbye as you fade into the ether.\n");
            break;
        } else if (choice < 1 || choice > MAX_FLOORS) {
            printf("Reality bends around invalid input. Please try again.\n");
            continue;
        }

        elevator.destinationFloor = choice - 1;
        while (elevator.currentFloor != elevator.destinationFloor) {
            moveElevator(&elevator);
            sleep(1);
        }

        displayFloorDescription(&elevator, entities);
        enterElevator(&elevator, entities);
        alightElevator(&elevator);
    }

    return 0;
}