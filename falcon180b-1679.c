//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 1000
#define MAX_WORD 100
#define MAX_NAME 100
#define MAX_ADDR 200
#define MAX_PHONE 20
#define MAX_EMAIL 100

typedef struct {
    char name[MAX_NAME];
    char address[MAX_ADDR];
    char phone[MAX_PHONE];
    char email[MAX_EMAIL];
} contact_t;

typedef struct {
    char first_name[MAX_NAME];
    char last_name[MAX_NAME];
} name_t;

typedef struct {
    int num_contacts;
    contact_t contacts[100];
} resume_t;

int num_lines = 0;
char line[MAX_LINE];
char word[MAX_WORD];
name_t name;
contact_t contact;
resume_t resume;

int main() {
    printf("Welcome to the C Resume Parsing System!\n");
    printf("Please enter your resume:\n");
    fgets(line, MAX_LINE, stdin);
    num_lines = 1;
    parse_resume();
    print_resume();
    return 0;
}

void parse_resume() {
    char* token = strtok(line, "\n");
    while (token!= NULL) {
        if (strlen(token) > 0) {
            num_lines++;
            if (num_lines == 1) {
                printf("Name: ");
                sscanf(token, "%s %s", name.first_name, name.last_name);
                strcpy(contact.name, name.first_name);
                strcat(contact.name, " ");
                strcat(contact.name, name.last_name);
            } else if (num_lines == 2) {
                printf("Address: ");
                sscanf(token, "%s", contact.address);
            } else if (num_lines == 3) {
                printf("Phone: ");
                sscanf(token, "%s", contact.phone);
            } else if (num_lines == 4) {
                printf("Email: ");
                sscanf(token, "%s", contact.email);
                resume.num_contacts++;
                resume.contacts[resume.num_contacts-1] = contact;
                memset(&contact, 0, sizeof(contact));
            }
        }
        token = strtok(NULL, "\n");
    }
}

void print_resume() {
    printf("\nName: %s\n", name.first_name);
    printf("Address: %s\n", contact.address);
    printf("Phone: %s\n", contact.phone);
    printf("Email: %s\n", contact.email);
}