//Falcon2-11B DATASET v1.0 Category: Resume Parsing System ; Style: Ada Lovelace
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Resume {
    char name[50];
    char email[50];
    char phone[20];
    char address[100];
};

struct Resume* parseResume(char* resume) {
    struct Resume* res = (struct Resume*)malloc(sizeof(struct Resume));
    if (res == NULL) {
        printf("Memory allocation failed\n");
        return NULL;
    }

    char* token = strtok(resume, ",");

    while (token!= NULL) {
        if (strncmp(token, "name", 5) == 0) {
            strcpy(res->name, token + 5);
        } else if (strncmp(token, "email", 5) == 0) {
            strcpy(res->email, token + 5);
        } else if (strncmp(token, "phone", 5) == 0) {
            strcpy(res->phone, token + 5);
        } else if (strncmp(token, "address", 7) == 0) {
            strcpy(res->address, token + 7);
        }

        token = strtok(NULL, ",");
    }

    return res;
}

int main() {
    char resume[] = "John Doe,john.doe@example.com,1234567890,123 Main St";
    struct Resume* parsedResume = parseResume(resume);

    if (parsedResume!= NULL) {
        printf("Name: %s\n", parsedResume->name);
        printf("Email: %s\n", parsedResume->email);
        printf("Phone: %s\n", parsedResume->phone);
        printf("Address: %s\n", parsedResume->address);
        free(parsedResume);
    } else {
        printf("Parsing failed\n");
    }

    return 0;
}