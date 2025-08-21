//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: all-encompassing
#include<stdio.h>
#include<stdlib.h>

struct hotel_room {
    int room_number;
    int price;
};

struct hotel {
    int num_rooms;
    struct hotel_room rooms[10];
};

struct guest {
    char* name;
    int room_number;
    int num_nights;
    int check_in_date;
    int check_out_date;
};

void check_in(struct hotel* hotel, struct guest* guest) {
    int room_number = 0;
    int found = 0;

    for(int i=0; i<hotel->num_rooms; i++) {
        if(hotel->rooms[i].room_number == guest->room_number && hotel->rooms[i].price == guest->num_nights) {
            hotel->rooms[i].room_number = 0;
            guest->room_number = 0;
            found = 1;
        }
    }

    if(found) {
        printf("Guest %s has checked in to room %d\n", guest->name, guest->room_number);
    } else {
        printf("No available room for guest %s\n", guest->name);
    }
}

int main() {
    struct hotel hotel;
    struct guest guest;

    hotel.num_rooms = 5;
    hotel.rooms[0].room_number = 101;
    hotel.rooms[0].price = 120;
    hotel.rooms[1].room_number = 102;
    hotel.rooms[1].price = 130;
    hotel.rooms[2].room_number = 103;
    hotel.rooms[2].price = 140;
    hotel.rooms[3].room_number = 104;
    hotel.rooms[3].price = 150;
    hotel.rooms[4].room_number = 105;
    hotel.rooms[4].price = 160;

    guest.name = "John Doe";
    guest.room_number = 102;
    guest.num_nights = 3;
    guest.check_in_date = 10;
    guest.check_out_date = 13;

    check_in(&hotel, &guest);

    return 0;
}