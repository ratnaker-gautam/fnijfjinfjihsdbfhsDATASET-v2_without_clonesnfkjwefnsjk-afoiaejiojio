//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Hotel {
    int capacity;
    int guests;
    char name[100];
};

void addGuest(struct Hotel* hotel, char* name) {
    if (hotel->guests < hotel->capacity) {
        strcpy(hotel->name, name);
        hotel->guests++;
        printf("Guest added successfully!\n");
    } else {
        printf("Hotel is full!\n");
    }
}

void removeGuest(struct Hotel* hotel, char* name) {
    for (int i = 0; i < hotel->guests; i++) {
        if (strcmp(hotel->name, name) == 0) {
            strcpy(hotel->name, hotel->name + 1);
            hotel->guests--;
            printf("Guest removed successfully!\n");
            break;
        }
    }
}

void displayGuests(struct Hotel* hotel) {
    printf("Hotel: %s\n", hotel->name);
    printf("Capacity: %d\n", hotel->capacity);
    printf("Guests: %d\n", hotel->guests);
}

int main() {
    struct Hotel myHotel;
    strcpy(myHotel.name, "My Hotel");
    myHotel.capacity = 10;
    myHotel.guests = 0;

    addGuest(&myHotel, "John Doe");
    addGuest(&myHotel, "Jane Doe");
    removeGuest(&myHotel, "John Doe");

    displayGuests(&myHotel);

    return 0;
}