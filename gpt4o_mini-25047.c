//GPT-4o-mini DATASET v1.0 Category: Haunted House Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CHOICES 3
#define MAX_DESCRIPTION 200

typedef struct Room {
    char description[MAX_DESCRIPTION];
    struct Room *choices[MAX_CHOICES];
    int num_choices;
} Room;

void initialize_hall(Room *hall);
void initialize_kitchen(Room *kitchen);
void initialize_cellar(Room *cellar);
void initialize_living_room(Room *living_room);

void explore(Room *room);

int main() {
    Room hall, kitchen, cellar, living_room;
    
    initialize_hall(&hall);
    initialize_kitchen(&kitchen);
    initialize_cellar(&cellar);
    initialize_living_room(&living_room);
    
    hall.choices[0] = &kitchen;
    hall.choices[1] = &cellar;
    hall.choices[2] = &living_room;
    hall.num_choices = 3;

    printf("Welcome to the Haunted House Simulator!\n");
    printf("You find yourself in a dimly lit hall...\n");
    
    explore(&hall);
    
    return 0;
}

void initialize_hall(Room *hall) {
    strcpy(hall->description, "This is a dark hall with cobwebs hanging from the ceiling. "
                                "There are doors leading to the kitchen, the cellar, and the living room.");
    hall->num_choices = 0;
}

void initialize_kitchen(Room *kitchen) {
    strcpy(kitchen->description, "You enter the kitchen. It's filled with old, rusty pots and pans. "
                                  "A strange smell wafts in the air, and you can hear faint whispers.");
    kitchen->num_choices = 0;
}

void initialize_cellar(Room *cellar) {
    strcpy(cellar->description, "The cellar is cold and musty, with shadows creeping along the walls. "
                                 "You see barrels and storage crates, but something feels wrong...");
    cellar->num_choices = 0;
}

void initialize_living_room(Room *living_room) {
    strcpy(living_room->description, "This living room is filled with dusty furniture and portraits "
                                      "that seem to follow your every move. The fireplace is cold and dark.");
    living_room->num_choices = 0;
}

void explore(Room *room) {
    int choice;
    
    printf("%s\n", room->description);
    
    if (room->num_choices > 0) {
        printf("Where would you like to go?\n");
        
        for (int i = 0; i < room->num_choices; i++) {
            printf("%d. %s\n", i + 1, room->choices[i]->description);
        }

        scanf("%d", &choice);
        
        if (choice > 0 && choice <= room->num_choices) {
            explore(room->choices[choice - 1]);
        } else {
            printf("That's not a valid choice. You stand still in fear...\n");
            explore(room);
        }
        
    } else {
        printf("There's nowhere left to go. You decide to sit down and reflect on your choices...\n");
    }
}