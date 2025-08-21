//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_FIELD_SIZE 256

typedef struct {
    char name[MAX_FIELD_SIZE];
    char email[MAX_FIELD_SIZE];
    char phone[MAX_FIELD_SIZE];
    char address[MAX_FIELD_SIZE];
} Contact;

void parse_line(char* line, Contact* contact) {
    char* field;
    char* value;
    field = strtok(line, ",");
    while (field!= NULL) {
        if (strcmp(field, "Name") == 0) {
            strcpy(contact->name, strtok(NULL, ","));
        } else if (strcmp(field, "Email") == 0) {
            strcpy(contact->email, strtok(NULL, ","));
        } else if (strcmp(field, "Phone") == 0) {
            strcpy(contact->phone, strtok(NULL, ","));
        } else if (strcmp(field, "Address") == 0) {
            strcpy(contact->address, strtok(NULL, ","));
        }
        field = strtok(NULL, ",");
    }
}

void print_contact(Contact* contact) {
    printf("Name: %s\n", contact->name);
    printf("Email: %s\n", contact->email);
    printf("Phone: %s\n", contact->phone);
    printf("Address: %s\n\n", contact->address);
}

int main() {
    FILE* file;
    char line[MAX_LINE_SIZE];
    Contact contact;
    file = fopen("contacts.csv", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        parse_line(line, &contact);
        print_contact(&contact);
    }
    fclose(file);
    return 0;
}