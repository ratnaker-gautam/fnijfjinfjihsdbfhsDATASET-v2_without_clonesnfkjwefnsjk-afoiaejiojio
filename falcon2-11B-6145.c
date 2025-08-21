//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: innovative
#include <stdio.h>
#include <stdlib.h>

struct PhoneBook {
    char name[20];
    char number[20];
};

void addContact(struct PhoneBook *book, char *name, char *number) {
    book->name[0] = name[0];
    book->name[1] = name[1];
    book->name[2] = name[2];
    book->name[3] = name[3];
    book->name[4] = name[4];
    book->name[5] = name[5];
    book->name[6] = name[6];
    book->name[7] = name[7];
    book->name[8] = name[8];
    book->name[9] = name[9];
    book->name[10] = name[10];
    book->name[11] = name[11];
    book->name[12] = name[12];
    book->name[13] = name[13];
    book->name[14] = name[14];
    book->name[15] = name[15];
    book->name[16] = name[16];
    book->name[17] = name[17];
    book->name[18] = name[18];
    book->name[19] = name[19];

    book->number[0] = number[0];
    book->number[1] = number[1];
    book->number[2] = number[2];
    book->number[3] = number[3];
    book->number[4] = number[4];
    book->number[5] = number[5];
    book->number[6] = number[6];
    book->number[7] = number[7];
    book->number[8] = number[8];
    book->number[9] = number[9];
    book->number[10] = number[10];
    book->number[11] = number[11];
    book->number[12] = number[12];
    book->number[13] = number[13];
    book->number[14] = number[14];
    book->number[15] = number[15];
    book->number[16] = number[16];
    book->number[17] = number[17];
    book->number[18] = number[18];
    book->number[19] = number[19];
}

void printContacts(struct PhoneBook *book) {
    printf("%s\n", book->name);
    printf("%s\n", book->number);
}

int main() {
    struct PhoneBook contacts[5];
    char name[20];
    char number[20];

    for (int i = 0; i < 5; i++) {
        contacts[i].name[0] = '\0';
        contacts[i].number[0] = '\0';
    }

    while (1) {
        printf("Enter name (or 'q' to quit): ");
        fgets(name, 20, stdin);

        if (strcmp(name, "q") == 0) {
            break;
        }

        printf("Enter number: ");
        fgets(number, 20, stdin);

        addContact(contacts, name, number);

        printf("Contacts:\n");

        for (int i = 0; i < 5; i++) {
            printContacts(&contacts[i]);
        }

        printf("\n");
    }

    return 0;
}