//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_NAME_LENGTH 64
#define MAX_EMAIL_LENGTH 128
#define MAX_PHONE_LENGTH 32
#define MAX_ADDRESS_LENGTH 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
    char address[MAX_ADDRESS_LENGTH];
} Contact;

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *token;
    Contact contact;
    int line_count = 0;

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        line_count++;

        // Remove leading/trailing whitespace
        char *trimmed_line = line;
        while (isspace(*trimmed_line)) {
            trimmed_line++;
        }
        char *end_of_line = &trimmed_line[strcspn(trimmed_line, "\n")];
        *end_of_line = '\0';

        // Parse name
        if (strstr(trimmed_line, "Name:") == trimmed_line) {
            token = strtok(trimmed_line, " ");
            strcpy(contact.name, token);
        }

        // Parse email
        else if (strstr(trimmed_line, "Email:") == trimmed_line) {
            token = strtok(trimmed_line, " ");
            strcpy(contact.email, token);
        }

        // Parse phone number
        else if (strstr(trimmed_line, "Phone:") == trimmed_line) {
            token = strtok(trimmed_line, " ");
            strcpy(contact.phone, token);
        }

        // Parse address
        else if (strstr(trimmed_line, "Address:") == trimmed_line) {
            token = strtok(trimmed_line, " ");
            strcpy(contact.address, token);
        }
    }

    fclose(fp);

    printf("Contact information:\n");
    printf("Name: %s\n", contact.name);
    printf("Email: %s\n", contact.email);
    printf("Phone: %s\n", contact.phone);
    printf("Address: %s\n", contact.address);

    return 0;
}