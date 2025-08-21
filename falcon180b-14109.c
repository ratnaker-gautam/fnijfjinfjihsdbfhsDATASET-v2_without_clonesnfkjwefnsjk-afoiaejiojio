//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME_LENGTH 50
#define MAX_ADDRESS_LENGTH 100
#define MAX_PHONE_LENGTH 20
#define MAX_EMAIL_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char address[MAX_ADDRESS_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Contact;

int main() {
    FILE *resume_file;
    char line[100];
    char *token;
    Contact contact;
    int contact_count = 0;

    // Open the resume file
    resume_file = fopen("resume.txt", "r");
    if (resume_file == NULL) {
        printf("Error: could not open resume file.\n");
        exit(1);
    }

    // Read the first line to get the name
    fgets(line, 100, resume_file);
    strcpy(contact.name, line);

    // Loop through the rest of the lines to get the address, phone, and email
    while (fgets(line, 100, resume_file)!= NULL) {
        token = strtok(line, ",");
        if (token!= NULL) {
            strcpy(contact.address, token);
        }
        token = strtok(NULL, ",");
        if (token!= NULL) {
            strcpy(contact.phone, token);
        }
        token = strtok(NULL, ",");
        if (token!= NULL) {
            strcpy(contact.email, token);
        }
        contact_count++;
    }

    // Print the contact information
    printf("Name: %s\n", contact.name);
    printf("Address: %s\n", contact.address);
    printf("Phone: %s\n", contact.phone);
    printf("Email: %s\n", contact.email);
    printf("Total contacts: %d\n", contact_count);

    // Close the resume file
    fclose(resume_file);

    return 0;
}