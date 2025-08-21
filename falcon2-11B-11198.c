//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ROOMS 100
#define MAX_ROOM_GUESTS 5

struct room {
    int room_number;
    char room_type[20];
    int guests[MAX_ROOM_GUESTS];
    int num_guests;
};

struct guest {
    char name[20];
    int room_number;
    int check_in_date;
    int check_out_date;
};

struct hotel {
    struct room rooms[MAX_ROOMS];
    struct guest guests[MAX_ROOMS * MAX_ROOM_GUESTS];
    int num_rooms;
    int num_guests;
};

void init_hotel(struct hotel* hotel) {
    hotel->num_rooms = 0;
    hotel->num_guests = 0;
    for (int i = 0; i < MAX_ROOMS; i++) {
        hotel->rooms[i].room_number = i + 1;
        hotel->rooms[i].num_guests = 0;
        for (int j = 0; j < MAX_ROOM_GUESTS; j++) {
            hotel->rooms[i].guests[j] = -1;
        }
    }
    for (int i = 0; i < MAX_ROOMS * MAX_ROOM_GUESTS; i++) {
        hotel->guests[i].room_number = -1;
        hotel->guests[i].check_in_date = 0;
        hotel->guests[i].check_out_date = 0;
    }
}

void print_hotel(struct hotel* hotel) {
    printf("Hotel Management System\n");
    printf("---------------------------------\n");
    printf("Rooms:\n");
    for (int i = 0; i < hotel->num_rooms; i++) {
        printf("Room %d: %s\n", i + 1, hotel->rooms[i].room_type);
        for (int j = 0; j < hotel->rooms[i].num_guests; j++) {
            printf("Guest %d in Room %d: %s\n", j + 1, i + 1, hotel->guests[i * MAX_ROOM_GUESTS + j].name);
        }
    }
    printf("---------------------------------\n");
    printf("Guests:\n");
    for (int i = 0; i < hotel->num_guests; i++) {
        printf("Guest %d: %s\n", i + 1, hotel->guests[i].name);
        printf("Room: %d\n", hotel->guests[i].room_number);
        printf("Check-in Date: %d\n", hotel->guests[i].check_in_date);
        printf("Check-out Date: %d\n", hotel->guests[i].check_out_date);
    }
}

int main() {
    struct hotel hotel;
    init_hotel(&hotel);
    print_hotel(&hotel);

    return 0;
}