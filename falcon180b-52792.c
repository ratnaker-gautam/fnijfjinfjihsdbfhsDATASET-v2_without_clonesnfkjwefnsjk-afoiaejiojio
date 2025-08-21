//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Contact;

int main() {
    FILE *file;
    Contact contacts[100];
    int num_contacts = 0;
    char buffer[1024];
    char *name, *email;

    // Open file
    file = fopen("contacts.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    // Read file
    while (fgets(buffer, sizeof(buffer), file)!= NULL) {
        name = strtok(buffer, ",");
        email = strtok(NULL, ",");

        // Validate name and email
        if (name == NULL || email == NULL || strlen(name) > MAX_NAME_LENGTH || strlen(email) > MAX_EMAIL_LENGTH) {
            printf("Error: invalid contact info.\n");
            continue;
        }

        // Add contact to list
        strcpy(contacts[num_contacts].name, name);
        strcpy(contacts[num_contacts].email, email);
        num_contacts++;
    }

    fclose(file);

    // Print contacts
    printf("Contacts:\n");
    for (int i = 0; i < num_contacts; i++) {
        printf("%s (%s)\n", contacts[i].name, contacts[i].email);
    }

    return 0;
}