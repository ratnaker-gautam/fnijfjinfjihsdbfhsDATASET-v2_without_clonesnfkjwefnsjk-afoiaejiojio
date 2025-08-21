//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NAME_LENGTH 100
#define MAX_ADDRESS_LENGTH 200
#define MAX_PHONE_LENGTH 20
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char address[MAX_ADDRESS_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Contact;

int main() {
    FILE *input_file = fopen("resume.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    Contact contact = {0};
    char line[MAX_LINE_LENGTH] = {0};
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        char *name_start = strstr(line, "Name:");
        if (name_start!= NULL) {
            name_start += strlen("Name:");
            strncpy(contact.name, name_start, MAX_NAME_LENGTH - 1);
        }

        char *address_start = strstr(line, "Address:");
        if (address_start!= NULL) {
            address_start += strlen("Address:");
            strncpy(contact.address, address_start, MAX_ADDRESS_LENGTH - 1);
        }

        char *phone_start = strstr(line, "Phone:");
        if (phone_start!= NULL) {
            phone_start += strlen("Phone:");
            strncpy(contact.phone, phone_start, MAX_PHONE_LENGTH - 1);
        }

        char *email_start = strstr(line, "Email:");
        if (email_start!= NULL) {
            email_start += strlen("Email:");
            strncpy(contact.email, email_start, MAX_EMAIL_LENGTH - 1);
        }
    }

    printf("Name: %s\n", contact.name);
    printf("Address: %s\n", contact.address);
    printf("Phone: %s\n", contact.phone);
    printf("Email: %s\n", contact.email);

    fclose(input_file);
    return 0;
}