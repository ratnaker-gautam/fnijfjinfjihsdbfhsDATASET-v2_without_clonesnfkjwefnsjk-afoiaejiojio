//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_FIELD_SIZE 100
#define MAX_LINE_SIZE 1000

typedef struct {
    char name[MAX_FIELD_SIZE];
    char address[MAX_FIELD_SIZE];
    char phone[MAX_FIELD_SIZE];
    char email[MAX_FIELD_SIZE];
} Contact;

typedef struct {
    Contact contacts[1000];
    int num_contacts;
} Resume;

void init_resume(Resume *r) {
    r->num_contacts = 0;
}

void add_contact(Resume *r, Contact c) {
    r->contacts[r->num_contacts++] = c;
}

void print_contact(Contact c) {
    printf("Name: %s\n", c.name);
    printf("Address: %s\n", c.address);
    printf("Phone: %s\n", c.phone);
    printf("Email: %s\n\n", c.email);
}

void print_resume(Resume r) {
    printf("Name\tAddress\tPhone\tEmail\n");
    for (int i = 0; i < r.num_contacts; i++) {
        print_contact(r.contacts[i]);
    }
}

int main() {
    FILE *f;
    char line[MAX_LINE_SIZE];
    char *token;
    Resume r;
    init_resume(&r);
    f = fopen("resume.txt", "r");
    if (f == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }
    while (fgets(line, MAX_LINE_SIZE, f)!= NULL) {
        token = strtok(line, "\t");
        if (token == NULL) {
            continue;
        }
        strcpy(r.contacts[r.num_contacts-1].name, token);
        token = strtok(NULL, "\t");
        strcpy(r.contacts[r.num_contacts-1].address, token);
        token = strtok(NULL, "\t");
        strcpy(r.contacts[r.num_contacts-1].phone, token);
        token = strtok(NULL, "\t");
        strcpy(r.contacts[r.num_contacts-1].email, token);
        r.num_contacts++;
    }
    fclose(f);
    print_resume(r);
    return 0;
}