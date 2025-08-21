//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct guest {
    char name[32];
    int room_number;
    time_t check_in_time;
    time_t check_out_time;
};

struct hotel {
    struct guest guests[100];
    int num_guests;
};

int main() {
    struct hotel hotel;

    srand(time(NULL));

    for (int i = 0; i < 100; i++) {
        hotel.guests[i].room_number = rand() % 100 + 1;
        hotel.guests[i].check_in_time = time(NULL);
        hotel.guests[i].check_out_time = time(NULL) + (rand() % 10 + 1) * 86400;
        sprintf(hotel.guests[i].name, "Guest %d", i + 1);
    }

    hotel.num_guests = 100;

    while (1) {
        int choice;

        printf("Welcome to the Hotel Management System.\n");
        printf("Please choose an option:\n");
        printf("1. Check in\n");
        printf("2. Check out\n");
        printf("3. List guests\n");
        printf("4. Quit\n");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                check_in(&hotel);
                break;
            case 2:
                check_out(&hotel);
                break;
            case 3:
                list_guests(&hotel);
                break;
            case 4:
                quit(&hotel);
                break;
            default:
                printf("Invalid choice.\n");
                break;
        }
    }

    return 0;
}

void check_in(struct hotel *hotel) {
    char name[32];
    int room_number;

    printf("Please enter your name:\n");
    scanf("%s", name);

    printf("Please enter your room number:\n");
    scanf("%d", &room_number);

    for (int i = 0; i < 100; i++) {
        if (hotel->guests[i].room_number == room_number) {
            hotel->guests[i].check_in_time = time(NULL);
            strcpy(hotel->guests[i].name, name);
            printf("You have been checked in.\n");
            return;
        }
    }

    printf("Invalid room number.\n");
}

void check_out(struct hotel *hotel) {
    int room_number;

    printf("Please enter your room number:\n");
    scanf("%d", &room_number);

    for (int i = 0; i < 100; i++) {
        if (hotel->guests[i].room_number == room_number) {
            hotel->guests[i].check_out_time = time(NULL);
            printf("You have been checked out.\n");
            return;
        }
    }

    printf("Invalid room number.\n");
}

void list_guests(struct hotel *hotel) {
    printf("The following guests are currently checked in:\n");
    for (int i = 0; i < 100; i++) {
        if (hotel->guests[i].check_in_time != 0 && hotel->guests[i].check_out_time == 0) {
            printf("%s, Room %d\n", hotel->guests[i].name, hotel->guests[i].room_number);
        }
    }
}

void quit(struct hotel *hotel) {
    printf("Thank you for using the Hotel Management System.\n");
    exit(0);
}