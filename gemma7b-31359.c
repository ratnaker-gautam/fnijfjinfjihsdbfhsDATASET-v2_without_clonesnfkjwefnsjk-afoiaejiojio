//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: funny
#include <stdio.h>
#include <string.h>

#define MAX_GUESTS 10

typedef struct Guest {
    char name[20];
    int room_number;
    int number_of_nights;
} Guest;

Guest guests[MAX_GUESTS];

void check_in(char *name, int room_number, int number_of_nights) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].name[0] == '\0') {
            strcpy(guests[i].name, name);
            guests[i].room_number = room_number;
            guests[i].number_of_nights = number_of_nights;
            return;
        }
    }

    printf("Error: No rooms available.\n");
}

void check_out(char *name) {
    for (int i = 0; i < MAX_GUESTS; i++) {
        if (strcmp(guests[i].name, name) == 0) {
            guests[i].name[0] = '\0';
            guests[i].room_number = -1;
            guests[i].number_of_nights = -1;
            return;
        }
    }

    printf("Error: Guest not found.\n");
}

int main() {
    check_in("John Doe", 101, 3);
    check_in("Jane Doe", 102, 2);
    check_out("John Doe");
    check_out("Jane Doe");

    for (int i = 0; i < MAX_GUESTS; i++) {
        if (guests[i].name[0] != '\0') {
            printf("Name: %s, Room Number: %d, Number of Nights: %d\n", guests[i].name, guests[i].room_number, guests[i].number_of_nights);
        }
    }

    return 0;
}