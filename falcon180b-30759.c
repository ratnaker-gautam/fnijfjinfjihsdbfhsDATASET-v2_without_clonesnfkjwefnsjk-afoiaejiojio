//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NAME_LENGTH 64
#define MAX_ADDRESS_LENGTH 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    char address[MAX_ADDRESS_LENGTH];
} contact;

contact contacts[100];
int num_contacts = 0;

void add_contact(char* name, char* address) {
    if (num_contacts >= 100) {
        printf("Error: Too many contacts.\n");
        return;
    }

    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].address, address);

    num_contacts++;
}

void print_contacts() {
    printf("Name\tEmail\n");
    for (int i = 0; i < num_contacts; i++) {
        printf("%s\t%s\n", contacts[i].name, contacts[i].address);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    FILE* input_file = fopen("contacts.txt", "r");

    if (input_file == NULL) {
        printf("Error: Unable to open input file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        char* name = strtok(line, "\t");
        char* address = strtok(NULL, "\n");

        if (name == NULL || address == NULL) {
            printf("Error: Invalid line format.\n");
            continue;
        }

        add_contact(name, address);
    }

    fclose(input_file);

    print_contacts();

    return 0;
}