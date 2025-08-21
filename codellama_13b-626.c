//Code Llama-13B DATASET v1.0 Category: Phone Book ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>

struct PhoneBookEntry {
    char name[32];
    char number[32];
};

void add_entry(struct PhoneBookEntry entry) {
    FILE *fp = fopen("phone_book.dat", "a");
    if (fp == NULL) {
        printf("Error opening file\n");
        return;
    }

    fwrite(&entry, sizeof(struct PhoneBookEntry), 1, fp);
    fclose(fp);
}

void search_entry(char *name) {
    FILE *fp = fopen("phone_book.dat", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        return;
    }

    struct PhoneBookEntry entry;
    while (fread(&entry, sizeof(struct PhoneBookEntry), 1, fp) == 1) {
        if (strcmp(entry.name, name) == 0) {
            printf("Phone number: %s\n", entry.number);
            return;
        }
    }

    printf("Entry not found\n");
    fclose(fp);
}

int main() {
    struct PhoneBookEntry entry1 = {"John", "1234567890"};
    struct PhoneBookEntry entry2 = {"Jane", "9876543210"};

    add_entry(entry1);
    add_entry(entry2);

    search_entry("John");
    search_entry("Jane");

    return 0;
}