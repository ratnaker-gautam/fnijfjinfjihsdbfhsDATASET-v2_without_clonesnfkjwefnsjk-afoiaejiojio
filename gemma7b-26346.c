//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

#define MAX_GUESTS 100

typedef struct Guest {
    char name[50];
    int room_no;
    int num_days;
    struct Guest* next;
} Guest;

Guest* insertGuest(Guest* head) {
    Guest* newGuest = (Guest*)malloc(sizeof(Guest));
    printf("Enter name: ");
    scanf("%s", newGuest->name);
    printf("Enter room number: ");
    scanf("%d", &newGuest->room_no);
    printf("Enter number of days: ");
    scanf("%d", &newGuest->num_days);

    newGuest->next = NULL;

    if (head == NULL) {
        head = newGuest;
    } else {
        Guest* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newGuest;
    }

    return head;
}

void printGuests(Guest* head) {
    Guest* temp = head;
    while (temp) {
        printf("Name: %s, Room Number: %d, Number of Days: %d\n", temp->name, temp->room_no, temp->num_days);
        temp = temp->next;
    }
}

int main() {
    Guest* head = NULL;

    while (1) {
        printf("Enter 1 to insert a guest, 2 to print guests, or 3 to exit: ");
        int choice = scanf("%d");

        switch (choice) {
            case 1:
                head = insertGuest(head);
                break;
            case 2:
                printGuests(head);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid input.\n");
        }
    }

    return 0;
}