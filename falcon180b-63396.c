//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 1024
#define MAX_NAME 64
#define MAX_EMAIL 128

typedef struct {
    char name[MAX_NAME];
    char email[MAX_EMAIL];
} contact;

int main() {
    FILE *file;
    char line[MAX_LINE];
    contact contacts[100];
    int num_contacts = 0;

    file = fopen("contacts.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE, file)!= NULL) {
        if (num_contacts >= 100) {
            printf("Error: too many contacts.\n");
            fclose(file);
            return 1;
        }

        char *name = strtok(line, ",");
        char *email = strtok(NULL, ",");

        if (name == NULL || email == NULL) {
            printf("Error: invalid line format.\n");
            fclose(file);
            return 1;
        }

        strcpy(contacts[num_contacts].name, name);
        strcpy(contacts[num_contacts].email, email);
        num_contacts++;
    }

    fclose(file);

    printf("Enter the name of the contact you want to search for: ");
    char search_name[MAX_NAME];
    fgets(search_name, MAX_NAME, stdin);
    search_name[strcspn(search_name, "\n")] = '\0';

    int found = 0;
    for (int i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].name, search_name) == 0) {
            printf("Name: %s\n", contacts[i].name);
            printf("Email: %s\n", contacts[i].email);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Contact not found.\n");
    }

    return 0;
}