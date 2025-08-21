//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: relaxed
#include <stdio.h>
#include <string.h>

#define MAX_GUESTS 10

typedef struct Guest {
    char name[50];
    int room_number;
    char status;
} Guest;

Guest guests[MAX_GUESTS];

void initialize_guests() {
    for (int i = 0; i < MAX_GUESTS; i++) {
        guests[i].name[0] = '\0';
        guests[i].room_number = 0;
        guests[i].status = 'O';
    }
}

void check_in(char *name, int room_number) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].name[0] == '\0') {
            strcpy(guests[i].name, name);
            guests[i].room_number = room_number;
            guests[i].status = 'C';
            return;
        }
    }

    printf("No rooms available.\n");
}

void check_out(char *name) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (strcmp(guests[i].name, name) == 0) {
            guests[i].name[0] = '\0';
            guests[i].room_number = 0;
            guests[i].status = 'O';
            printf("Check out successful.\n");
            return;
        }
    }

    printf("Guest not found.\n");
}

int main() {
    initialize_guests();

    check_in("John Doe", 101);
    check_in("Jane Doe", 102);
    check_out("John Doe");
    check_out("Bob Smith");

    for (int i = 0; i < MAX_GUESTS; i++) {
        printf("Name: %s, Room Number: %d, Status: %c\n", guests[i].name, guests[i].room_number, guests[i].status);
    }

    return 0;
}