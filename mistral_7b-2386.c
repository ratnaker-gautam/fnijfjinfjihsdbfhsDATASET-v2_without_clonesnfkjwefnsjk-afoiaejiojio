//MISTRAL-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE 100
#define MAX_CHOICES 5

typedef struct {
    char description[MAX_LINE];
    char *choices[MAX_CHOICES];
    int num_choices;
} Room;

Room rooms[10];
int current_room = 0;

void print_room_description() {
    printf("%s\n", rooms[current_room].description);
}

void process_choice(int choice) {
    if (choice >= 0 && choice < rooms[current_room].num_choices) {
        current_room = rooms[current_room].choices[choice] - 1;
        print_room_description();
    } else {
        printf("Invalid choice. Try again.\n");
        process_choice(getchar() - '0');
    }
}

void setup_rooms() {
    int i;

    strcpy(rooms[0].description, "You are in a small, dimly lit room. There are doors to the north and east.\n");
    rooms[0].num_choices = 2;
    rooms[0].choices[0] = malloc(sizeof(char*) * 6);
    strcpy(rooms[0].choices[0], "north");
    strcpy(rooms[0].choices[1], "east");

    strcpy(rooms[1].description, "You are in a large, open room. There is a door to the south.\n");
    rooms[1].num_choices = 1;
    rooms[1].choices[0] = malloc(sizeof(char*) * 4);
    strcpy(rooms[1].choices[0], "south");

    strcpy(rooms[2].description, "You are in a dark, damp cave. There are no obvious exits.\n");
    rooms[2].num_choices = 0;

    for (i = 0; i < 10; i++) {
        if (i != 0 && i != 1 && i != 2) {
            rooms[i].description[0] = '\0';
            rooms[i].num_choices = 0;
        }
    }

    rooms[0].choices[0][5] = '\0';
    rooms[1].choices[0][4] = '\0';
}

int main() {
    setup_rooms();
    print_room_description();

    while (1) {
        int choice;

        printf("> ");
        scanf("%d", &choice);

        process_choice(choice);
    }

    return 0;
}