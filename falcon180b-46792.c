//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIST_SIZE 1000
#define MAX_EMAIL_LENGTH 50

typedef struct {
    char name[MAX_EMAIL_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} contact;

contact list[MAX_LIST_SIZE];
int num_contacts = 0;

void add_contact(char* name, char* email) {
    if (num_contacts >= MAX_LIST_SIZE) {
        printf("Error: List is full.\n");
        return;
    }
    strcpy(list[num_contacts].name, name);
    strcpy(list[num_contacts].email, email);
    num_contacts++;
}

void remove_contact(int index) {
    if (index >= num_contacts || index < 0) {
        printf("Error: Invalid contact index.\n");
        return;
    }
    num_contacts--;
    for (int i = index; i < num_contacts; i++) {
        strcpy(list[i].name, list[i+1].name);
        strcpy(list[i].email, list[i+1].email);
    }
}

void print_list() {
    printf("Name\tEmail\n");
    for (int i = 0; i < num_contacts; i++) {
        printf("%s\t%s\n", list[i].name, list[i].email);
    }
}

int main() {
    add_contact("John Doe", "johndoe@example.com");
    add_contact("Jane Doe", "janedoe@example.com");
    print_list();
    remove_contact(0);
    print_list();
    return 0;
}