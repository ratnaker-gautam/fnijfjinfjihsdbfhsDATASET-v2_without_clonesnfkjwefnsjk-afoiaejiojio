//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: relaxed
#include <stdio.h>

int CheckIn(const char* guest_name, int room_number) {
    printf("Guest %s has checked in to room %d.\n", guest_name, room_number);
    return 0;
}

int CheckOut(const char* guest_name) {
    printf("Guest %s has checked out.\n", guest_name);
    return 0;
}

int RoomAvailability(int room_number) {
    if (room_number >= 0 && room_number <= 99) {
        printf("Room %d is available.\n", room_number);
        return 1;
    }
    return 0;
}

int RoomCleaning(int room_number) {
    printf("Cleaning room %d.\n", room_number);
    return 0;
}

int RoomMaintenance(int room_number) {
    printf("Performing maintenance in room %d.\n", room_number);
    return 0;
}

int RoomService(int room_number) {
    printf("Serving room %d.\n", room_number);
    return 0;
}

int main() {
    int hotel_management_system() {
        printf("Welcome to the Hotel Management System!\n");
        CheckIn("John Doe", 101);
        CheckOut("Jane Smith");
        printf("%s\n", RoomAvailability(100));
        RoomCleaning(102);
        RoomMaintenance(103);
        RoomService(104);
        return 0;
    }

    hotel_management_system();

    return 0;
}