//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct guest {
    char name[100];
    char room[100];
    char status[10];
} Guest;

int main() {
    Guest guests[10];

    int numGuests = 0;
    char command[100];
    char response[100];

    printf("Welcome to the Happy Hotel!\n");

    while (1) {
        printf("What would you like to do? (check-in, check-out, view guests)\n");
        fgets(command, sizeof(command), stdin);

        if (strcmp(command, "check-in") == 0) {
            fgets(response, sizeof(response), stdin);

            if (strcmp(response, "yes") == 0) {
                printf("Great! Let's get started.\n");
            } else {
                printf("Sorry, please type 'yes' or 'no'.\n");
            }

            fgets(response, sizeof(response), stdin);
            sscanf(response, "%s %s %s", guests[numGuests].name, guests[numGuests].room, guests[numGuests].status);
            numGuests++;
        } else if (strcmp(command, "check-out") == 0) {
            fgets(response, sizeof(response), stdin);

            if (strcmp(response, "yes") == 0) {
                printf("No problem! We'll take care of that for you.\n");
            } else {
                printf("Sorry, please type 'yes' or 'no'.\n");
            }

            fgets(response, sizeof(response), stdin);
            sscanf(response, "%s %s %s", guests[numGuests].name, guests[numGuests].room, guests[numGuests].status);
            numGuests--;
        } else if (strcmp(command, "view guests") == 0) {
            printf("Here are our guests:\n");

            for (int i = 0; i < numGuests; i++) {
                printf("Name: %s\nRoom: %s\nStatus: %s\n", guests[i].name, guests[i].room, guests[i].status);
            }
        } else {
            printf("Sorry, I don't understand that command.\n");
        }
    }

    return 0;
}