//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[50];
    char number[20];
} PhoneBookEntry;

typedef struct {
    PhoneBookEntry entries[100];
    int entryCount;
} PhoneBook;

PhoneBook newPhoneBook() {
    PhoneBook pb;
    pb.entryCount = 0;
    return pb;
}

void addPhoneBookEntry(PhoneBook *pb, char *name, char *number) {
    if (pb->entryCount >= 100) {
        printf("Sorry, but the phone book is full. Try again later!\n");
        return;
    }
    strcpy(pb->entries[pb->entryCount].name, name);
    strcpy(pb->entries[pb->entryCount].number, number);
    pb->entryCount++;
}

void printPhoneBook(PhoneBook pb) {
    if (pb.entryCount == 0) {
        printf("Phone book is empty\n");
        return;
    }
    printf("Phone book:\n");
    for (int i = 0; i < pb.entryCount; i++) {
        printf("%s: %s\n", pb.entries[i].name, pb.entries[i].number);
    }
}

int main() {
    PhoneBook pb = newPhoneBook();
    addPhoneBookEntry(&pb, "John", "1234567890");
    addPhoneBookEntry(&pb, "Jane", "9876543210");
    printPhoneBook(pb);

    return 0;
}