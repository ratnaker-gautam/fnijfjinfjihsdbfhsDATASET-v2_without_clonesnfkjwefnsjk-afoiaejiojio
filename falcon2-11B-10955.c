//Falcon2-11B DATASET v1.0 Category: Haunted House Simulator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <unistd.h>

#define NUM_ROOMS 4

void enter_room(int room_num) {
    if (room_num < 1 || room_num > NUM_ROOMS) {
        printf("Invalid room number. Please try again.\n");
        return;
    }

    if (room_num == 1) {
        printf("You enter the first room. It is dark and musty.\n");
    } else if (room_num == 2) {
        printf("You enter the second room. It is full of cobwebs.\n");
    } else if (room_num == 3) {
        printf("You enter the third room. It is freezing cold.\n");
    } else {
        printf("You enter the fourth room. It is filled with creepy dolls.\n");
    }

    printf("Type 'exit' to leave the room.\n");
    char c;
    scanf("%c", &c);
    if (c == 'x') {
        exit_room();
    }
}

void exit_room() {
    printf("You leave the room.\n");
    printf("Type 'enter' to enter another room.\n");
    char c;
    scanf("%c", &c);
    if (c == 'e') {
        enter_room(1);
    }
}

void display_room(int room_num) {
    if (room_num < 1 || room_num > NUM_ROOMS) {
        printf("Invalid room number. Please try again.\n");
        return;
    }

    if (room_num == 1) {
        printf("You are in the first room.\n");
    } else if (room_num == 2) {
        printf("You are in the second room.\n");
    } else if (room_num == 3) {
        printf("You are in the third room.\n");
    } else {
        printf("You are in the fourth room.\n");
    }
}

void main() {
    int room_num;
    while (true) {
        printf("Which room would you like to visit? (1-4)\n");
        scanf("%d", &room_num);
        if (room_num < 1 || room_num > NUM_ROOMS) {
            printf("Invalid room number. Please try again.\n");
            continue;
        }

        if (room_num == 1) {
            enter_room(1);
        } else if (room_num == 2) {
            enter_room(2);
        } else if (room_num == 3) {
            enter_room(3);
        } else {
            enter_room(4);
        }
    }

    printf("Thank you for visiting the haunted house!\n");
    exit(0);
}