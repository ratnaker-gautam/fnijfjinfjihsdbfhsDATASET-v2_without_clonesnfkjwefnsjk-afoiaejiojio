//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>

#define MAX_GUESTS 100

typedef struct Guest {
    char name[50];
    int room;
} Guest;

Guest guests[MAX_GUESTS];
int numGuests = 0;

void addGuest(const char* name, int room) {
    Guest newGuest;
    strcpy(newGuest.name, name);
    newGuest.room = room;
    guests[numGuests++] = newGuest;
}

void removeGuest(int room) {
    for (int i = 0; i < numGuests; i++) {
        if (guests[i].room == room) {
            for (int j = i; j < numGuests - 1; j++) {
                guests[j] = guests[j + 1];
            }
            numGuests--;
            break;
        }
    }
}

void listGuests() {
    for (int i = 0; i < numGuests; i++) {
        printf("%s (%d)\n", guests[i].name, guests[i].room);
    }
}

int main() {
    addGuest("Alice", 101);
    addGuest("Bob", 102);
    addGuest("Charlie", 103);

    listGuests();
    removeGuest(101);

    listGuests();

    return 0;
}