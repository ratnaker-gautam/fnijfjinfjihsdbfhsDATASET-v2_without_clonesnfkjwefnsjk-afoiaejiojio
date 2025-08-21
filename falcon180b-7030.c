//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100

typedef struct {
    char* name;
    char* address;
    char* phone;
    char* email;
} ContactInfo;

ContactInfo* parseResume(char* resume) {
    ContactInfo* result = NULL;
    char* line = strtok(resume, "\n");
    while (line!= NULL) {
        if (strstr(line, "Name:")!= NULL) {
            char* name = strtok(line, " ");
            char* lastName = strtok(NULL, " ");
            result->name = malloc(MAX_WORD_LENGTH);
            strcpy(result->name, name);
            strcat(result->name, " ");
            strcat(result->name, lastName);
        } else if (strstr(line, "Address:")!= NULL) {
            char* address = strtok(line, " ");
            result->address = malloc(MAX_WORD_LENGTH);
            strcpy(result->address, address);
        } else if (strstr(line, "Phone:")!= NULL) {
            char* phone = strtok(line, " ");
            result->phone = malloc(MAX_WORD_LENGTH);
            strcpy(result->phone, phone);
        } else if (strstr(line, "Email:")!= NULL) {
            char* email = strtok(line, " ");
            result->email = malloc(MAX_WORD_LENGTH);
            strcpy(result->email, email);
        }
        line = strtok(NULL, "\n");
    }
    return result;
}

void printContactInfo(ContactInfo* contact) {
    printf("Name: %s\n", contact->name);
    printf("Address: %s\n", contact->address);
    printf("Phone: %s\n", contact->phone);
    printf("Email: %s\n", contact->email);
}

int main() {
    char* resume = "Name: John Doe\nAddress: 123 Main St\nPhone: 555-1234\nEmail: johndoe@email.com";
    ContactInfo* contact = parseResume(resume);
    printContactInfo(contact);
    free(contact->name);
    free(contact->address);
    free(contact->phone);
    free(contact->email);
    free(contact);
    return 0;
}