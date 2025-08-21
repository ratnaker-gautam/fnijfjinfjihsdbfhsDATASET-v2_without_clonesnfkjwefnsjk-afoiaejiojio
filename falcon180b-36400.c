//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024

struct Person {
    char name[MAX_LINE_SIZE];
    char email[MAX_LINE_SIZE];
    char phone[MAX_LINE_SIZE];
    char address[MAX_LINE_SIZE];
    char education[MAX_LINE_SIZE];
    char experience[MAX_LINE_SIZE];
};

struct Person parseResume(char* resume) {
    struct Person person = {0};
    char* delimiter = ",";
    char* token = strtok(resume, delimiter);
    while (token!= NULL) {
        if (strcmp(token, "Name:") == 0) {
            strcpy(person.name, strtok(NULL, delimiter));
        } else if (strcmp(token, "Email:") == 0) {
            strcpy(person.email, strtok(NULL, delimiter));
        } else if (strcmp(token, "Phone:") == 0) {
            strcpy(person.phone, strtok(NULL, delimiter));
        } else if (strcmp(token, "Address:") == 0) {
            strcpy(person.address, strtok(NULL, delimiter));
        } else if (strcmp(token, "Education:") == 0) {
            strcpy(person.education, strtok(NULL, delimiter));
        } else if (strcmp(token, "Experience:") == 0) {
            strcpy(person.experience, strtok(NULL, delimiter));
        }
        token = strtok(NULL, delimiter);
    }
    return person;
}

void printPerson(struct Person person) {
    printf("Name: %s\n", person.name);
    printf("Email: %s\n", person.email);
    printf("Phone: %s\n", person.phone);
    printf("Address: %s\n", person.address);
    printf("Education: %s\n", person.education);
    printf("Experience: %s\n", person.experience);
}

int main() {
    char resume[] = "Name: John Doe, Email: john.doe@example.com, Phone: 555-1234, Address: 123 Main St, Education: BS in Computer Science, Experience: 5 years as a software developer";
    struct Person person = parseResume(resume);
    printPerson(person);
    return 0;
}