//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ROOMS 10

typedef struct {
    char name[20];
    int light_status;
} Room;

Room rooms[MAX_ROOMS];

void initialize_rooms() {
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        strcpy(rooms[i].name, "Unnamed Room");
        rooms[i].light_status = 0;
    }
}

int get_room_index(char *name) {
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        if (strcmp(name, rooms[i].name) == 0) {
            return i;
        }
    }
    return -1;
}

void set_light_status(int room_index, int status) {
    if (room_index >= 0 && room_index < MAX_ROOMS) {
        rooms[room_index].light_status = status;
    } else {
        printf("Invalid room index.\n");
    }
}

void print_room_list() {
    int i;
    printf("Room List:\n");
    for (i = 0; i < MAX_ROOMS; i++) {
        printf("%d. %s - %s\n", i+1, rooms[i].name, rooms[i].light_status? "Light On" : "Light Off");
    }
}

int main() {
    int choice;
    char input[100];

    initialize_rooms();

    while (1) {
        printf("\nSmart Home Light Control\n");
        printf("1. Rename Room\n");
        printf("2. Turn Light On/Off\n");
        printf("3. Print Room List\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter room name: ");
                scanf("%s", input);
                int room_index = get_room_index(input);
                if (room_index >= 0) {
                    printf("Enter new room name: ");
                    scanf("%s", input);
                    strcpy(rooms[room_index].name, input);
                }
                break;
            case 2:
                printf("Enter room name: ");
                scanf("%s", input);
                room_index = get_room_index(input);
                if (room_index >= 0) {
                    printf("Enter light status (0 for off, 1 for on): ");
                    scanf("%d", &rooms[room_index].light_status);
                }
                break;
            case 3:
                print_room_list();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}