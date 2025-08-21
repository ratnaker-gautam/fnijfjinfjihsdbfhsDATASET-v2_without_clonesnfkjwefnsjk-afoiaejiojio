//LLAMA2-13B DATASET v1.0 Category: Hotel Management System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 20
#define MIN_NIGHTS 1

typedef struct {
    char name[50];
    char email[50];
    int checkin_date;
    int checkout_date;
    int num_nights;
    int room_id;
} guest_t;

typedef struct {
    char name[20];
    int num_guests;
} room_t;

guest_t guests[MAX_GUESTS];
room_t rooms[MAX_ROOMS];

int main() {
    int i, j, k;
    for (i = 0; i < MAX_ROOMS; i++) {
        rooms[i].num_guests = 0;
    }

    for (i = 0; i < MAX_GUESTS; i++) {
        printf("Guest %d: Name: ", i + 1);
        fgets(guests[i].name, 50, stdin);
        printf("Email: ");
        fgets(guests[i].email, 50, stdin);
        printf("Check-in Date: ");
        scanf("%d", &guests[i].checkin_date);
        printf("Checkout Date: ");
        scanf("%d", &guests[i].checkout_date);
        printf("Number of Nights: ");
        scanf("%d", &guests[i].num_nights);
        rooms[guests[i].room_id].num_guests++;
    }

    for (i = 0; i < MAX_ROOMS; i++) {
        printf("Room %d: %s\n", i + 1, rooms[i].name);
    }

    for (i = 0; i < MAX_GUESTS; i++) {
        printf("Guest %d: %s, checking in on %d and checking out on %d, staying for %d nights\n",
            i + 1, guests[i].name, guests[i].checkin_date, guests[i].checkout_date, guests[i].num_nights);
    }

    return 0;
}