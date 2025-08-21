//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_ROOMS 5

typedef struct {
    char name[20];
    int is_taken;
} Item;

typedef struct {
    char description[100];
    Item items[MAX_ITEMS];
    int item_count;
} Room;

Room rooms[MAX_ROOMS];
int current_room = 0;

// Function prototypes
void init_rooms();
void print_room();
void take_item(char *item_name);
void drop_item(char *item_name);
void puzzle_one();
void puzzle_two();
int room_with_puzzle();

int main() {
    char command[100];

    init_rooms();

    while (1) {
        print_room();
        printf("What would you like to do? ");
        
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            printf("Thank you for playing! Goodbye!\n");
            break;
        }
        else if (strncmp(command, "take ", 5) == 0) {
            take_item(command + 5);
        }
        else if (strncmp(command, "drop ", 5) == 0) {
            drop_item(command + 5);
        }
        else if (strcmp(command, "solve puzzle") == 0) {
            if (room_with_puzzle() == current_room) {
                puzzle_one(); // Example of a puzzle
            } else {
                printf("There's no puzzle here to solve!\n");
            }
        }
        else {
            printf("Unknown command: '%s'. Try again.\n", command);
        }
    }

    return 0;
}

void init_rooms() {
    strcpy(rooms[0].description, "Room 1: A dimly lit library filled with old books.");
    strcpy(rooms[0].items[0].name, "book"); 
    rooms[0].item_count = 1;

    strcpy(rooms[1].description, "Room 2: A dark cave with echoes of dripping water.");
    strcpy(rooms[1].items[0].name, "torch"); 
    rooms[1].item_count = 1;

    strcpy(rooms[2].description, "Room 3: A mysterious chamber with a closed door.");
    rooms[2].item_count = 0;

    strcpy(rooms[3].description, "Room 4: An empty room with strange symbols on the walls.");
    rooms[3].item_count = 0;

    strcpy(rooms[4].description, "Room 5: An exit that sparkles in the light, but is locked.");
    rooms[4].item_count = 0;
}

void print_room() {
    printf("\nYou are in %s\n", rooms[current_room].description);
    printf("You see:\n");
    for (int i = 0; i < rooms[current_room].item_count; i++) {
        if (!rooms[current_room].items[i].is_taken) {
            printf("- %s\n", rooms[current_room].items[i].name);
        }
    }
}

void take_item(char *item_name) {
    for (int i = 0; i < rooms[current_room].item_count; i++) {
        if (strcmp(rooms[current_room].items[i].name, item_name) == 0 && !rooms[current_room].items[i].is_taken) {
            rooms[current_room].items[i].is_taken = 1;
            printf("You have taken the %s.\n", item_name);
            return;
        }
    }
    printf("This item cannot be taken.\n");
}

void drop_item(char *item_name) {
    for (int i = 0; i < rooms[current_room].item_count; i++) {
        if (strcmp(rooms[current_room].items[i].name, item_name) == 0 && rooms[current_room].items[i].is_taken) {
            rooms[current_room].items[i].is_taken = 0;
            printf("You have dropped the %s.\n", item_name);
            return;
        }
    }
    printf("You do not have this item to drop.\n");
}

void puzzle_one() {
    char answer[20];
    printf("Puzzle: What is 5 multiplied by 6? ");
    fgets(answer, sizeof(answer), stdin);
    answer[strcspn(answer, "\n")] = 0; // Remove newline character

    if (strcmp(answer, "30") == 0) {
        printf("Correct! You have solved the puzzle.\n");
    } else {
        printf("Wrong answer. Try again later.\n");
    }
}

int room_with_puzzle() {
    return 3; // Just an example, return room index where puzzle exists.
}