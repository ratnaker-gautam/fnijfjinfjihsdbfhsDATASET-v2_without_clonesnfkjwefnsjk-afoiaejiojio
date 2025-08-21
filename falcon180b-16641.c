//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 1000
#define MAX_EMAIL_LEN 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} Contact;

int main() {
    FILE *file;
    Contact contacts[MAX_EMAILS];
    int num_contacts = 0;

    // Open the contacts file
    file = fopen("contacts.txt", "r");
    if (file == NULL) {
        printf("Error: could not open contacts file.\n");
        return 1;
    }

    // Read in the contacts
    char line[MAX_EMAIL_LEN];
    while (fgets(line, MAX_EMAIL_LEN, file)!= NULL) {
        if (num_contacts >= MAX_EMAILS) {
            printf("Error: too many contacts.\n");
            fclose(file);
            return 1;
        }
        char *name_start = strchr(line, ',');
        if (name_start == NULL) {
            printf("Error: malformed contact line.\n");
            fclose(file);
            return 1;
        }
        *name_start = '\0';
        strcpy(contacts[num_contacts].name, line);
        name_start++;
        strcpy(contacts[num_contacts].email, name_start);
        num_contacts++;
    }
    fclose(file);

    // Print out the contacts
    printf("Contacts:\n");
    for (int i = 0; i < num_contacts; i++) {
        printf("%s (%s)\n", contacts[i].name, contacts[i].email);
    }

    // Save the contacts to a new file
    file = fopen("contacts_sorted.txt", "w");
    if (file == NULL) {
        printf("Error: could not open contacts file.\n");
        return 1;
    }
    for (int i = 0; i < num_contacts; i++) {
        fprintf(file, "%s,%s\n", contacts[i].name, contacts[i].email);
    }
    fclose(file);

    return 0;
}