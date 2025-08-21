//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct PhoneBook {
    char name[100];
    char phone[20];
};

void addEntry(struct PhoneBook *pb) {
    printf("Enter name: ");
    scanf("%s", pb->name);
    printf("Enter phone: ");
    scanf("%s", pb->phone);
}

void searchEntry(struct PhoneBook *pb, char *name) {
    if (strcmp(pb->name, name) == 0)
        printf("%s's phone number is %s.\n", pb->name, pb->phone);
    else
        printf("Sorry, %s is not in the phone book.\n", name);
}

void main() {
    struct PhoneBook pb[100];
    int count = 0;

    while (1) {
        printf("\n1. Add Entry\n2. Search Entry\n3. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addEntry(&pb[count]);
                count++;
                break;
            case 2:
                printf("Enter name: ");
                char name[100];
                scanf("%s", name);
                searchEntry(&pb[count - 1], name);
                break;
            case 3:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid option.\n");
        }
    }
}