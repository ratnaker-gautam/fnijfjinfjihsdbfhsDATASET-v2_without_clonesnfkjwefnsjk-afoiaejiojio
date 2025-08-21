//Falcon2-11B DATASET v1.0 Category: Phone Book ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 100
#define MAX_NUMBER_LENGTH 20
#define MAX_BOOK_SIZE 100

struct PhoneBook {
    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];
};

typedef struct PhoneBook PhoneBook;

PhoneBook* createPhoneBook() {
    PhoneBook* pb = (PhoneBook*)malloc(sizeof(PhoneBook));
    if (pb == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    strcpy(pb->name, "");
    strcpy(pb->number, "");
    return pb;
}

int addPhoneBookEntry(PhoneBook* pb, char* name, char* number) {
    if (strlen(name) > MAX_NAME_LENGTH || strlen(number) > MAX_NUMBER_LENGTH) {
        fprintf(stderr, "Name or number exceeds maximum length\n");
        return -1;
    }
    if (strlen(name) == 0 || strlen(number) == 0) {
        fprintf(stderr, "Name or number cannot be empty\n");
        return -1;
    }
    strcpy(pb->name, name);
    strcpy(pb->number, number);
    return 0;
}

int searchPhoneBookEntry(PhoneBook* pb, char* name) {
    if (strlen(name) > MAX_NAME_LENGTH) {
        fprintf(stderr, "Name exceeds maximum length\n");
        return -1;
    }
    if (strlen(name) == 0) {
        fprintf(stderr, "Name cannot be empty\n");
        return -1;
    }
    if (strlen(pb->name) == 0) {
        fprintf(stderr, "Phone book is empty\n");
        return -1;
    }
    if (strcmp(name, pb->name) == 0) {
        printf("%s\n", pb->number);
        return 0;
    }
    return -1;
}

int deletePhoneBookEntry(PhoneBook* pb, char* name) {
    if (strlen(name) > MAX_NAME_LENGTH) {
        fprintf(stderr, "Name exceeds maximum length\n");
        return -1;
    }
    if (strlen(name) == 0) {
        fprintf(stderr, "Name cannot be empty\n");
        return -1;
    }
    if (strlen(pb->name) == 0) {
        fprintf(stderr, "Phone book is empty\n");
        return -1;
    }
    if (strcmp(name, pb->name) == 0) {
        strcpy(pb->name, "");
        strcpy(pb->number, "");
        return 0;
    }
    return -1;
}

int updatePhoneBookEntry(PhoneBook* pb, char* name, char* number) {
    if (strlen(name) > MAX_NAME_LENGTH || strlen(number) > MAX_NUMBER_LENGTH) {
        fprintf(stderr, "Name or number exceeds maximum length\n");
        return -1;
    }
    if (strlen(name) == 0 || strlen(number) == 0) {
        fprintf(stderr, "Name or number cannot be empty\n");
        return -1;
    }
    if (strcmp(name, pb->name)!= 0) {
        fprintf(stderr, "Name does not exist in the phone book\n");
        return -1;
    }
    strcpy(pb->number, number);
    return 0;
}

int main() {
    PhoneBook* pb = createPhoneBook();
    if (pb == NULL) {
        return 1;
    }

    char name[MAX_NAME_LENGTH];
    char number[MAX_NUMBER_LENGTH];

    printf("Enter a name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';
    int result = addPhoneBookEntry(pb, name, number);
    if (result == 0) {
        printf("Entry added successfully\n");
    } else if (result == -1) {
        printf("Failed to add entry\n");
    } else {
        printf("Unknown error\n");
    }

    printf("Search for a name: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';
    result = searchPhoneBookEntry(pb, name);
    if (result == 0) {
        printf("Entry found\n");
    } else if (result == -1) {
        printf("Entry not found\n");
    } else {
        printf("Unknown error\n");
    }

    printf("Update entry: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';
    fgets(number, sizeof(number), stdin);
    number[strcspn(number, "\n")] = '\0';
    result = updatePhoneBookEntry(pb, name, number);
    if (result == 0) {
        printf("Entry updated successfully\n");
    } else if (result == -1) {
        printf("Failed to update entry\n");
    } else {
        printf("Unknown error\n");
    }

    printf("Delete entry: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0';
    result = deletePhoneBookEntry(pb, name);
    if (result == 0) {
        printf("Entry deleted successfully\n");
    } else if (result == -1) {
        printf("Failed to delete entry\n");
    } else {
        printf("Unknown error\n");
    }

    free(pb);
    return 0;
}