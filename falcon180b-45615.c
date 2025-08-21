//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_EMAILS 1000

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAILS][100];
    int num_emails;
} Contact;

void add_email(Contact *contact, char *email) {
    int i;
    for (i = 0; i < contact->num_emails; i++) {
        if (strcmp(contact->email[i], email) == 0) {
            return;
        }
    }
    strcpy(contact->email[contact->num_emails], email);
    contact->num_emails++;
}

int main() {
    FILE *file;
    Contact contacts[100];
    int num_contacts = 0;
    char line[100];
    char *token;

    // Open file
    file = fopen("contacts.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    // Read in contacts
    while (fgets(line, sizeof(line), file)!= NULL) {
        token = strtok(line, ",");
        strcpy(contacts[num_contacts].name, token);
        contacts[num_contacts].num_emails = 0;
        while ((token = strtok(NULL, ","))!= NULL) {
            add_email(&contacts[num_contacts], token);
        }
        num_contacts++;
    }

    fclose(file);

    // Print contacts
    printf("Name\tEmail(s)\n");
    for (int i = 0; i < num_contacts; i++) {
        printf("%s\t", contacts[i].name);
        for (int j = 0; j < contacts[i].num_emails; j++) {
            printf("%s\t", contacts[i].email[j]);
        }
        printf("\n");
    }

    return 0;
}