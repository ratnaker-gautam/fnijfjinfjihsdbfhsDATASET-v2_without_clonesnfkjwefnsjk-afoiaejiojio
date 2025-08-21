//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
#include <sys/types.h>
#include <dirent.h>

#define MAX_NAME_LEN 256
#define MAX_PHONE_NUM_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    char phone_num[MAX_PHONE_NUM_LEN];
} contact_t;

contact_t contacts[50];
int num_contacts = 0;

void add_contact(char *name, char *phone_num) {
    if (num_contacts == sizeof(contacts) / sizeof(contacts[0])) {
        printf("Error: Maximum number of contacts reached\n");
        return;
    }

    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].phone_num, phone_num);
    num_contacts++;
}

void print_contacts() {
    int i;

    for (i = 0; i < num_contacts; i++) {
        printf("%d: %s %s\n", i, contacts[i].name, contacts[i].phone_num);
    }
}

int main() {
    char name[MAX_NAME_LEN];
    char phone_num[MAX_PHONE_NUM_LEN];

    // Example usage
    add_contact("John Doe", "555-1234");
    add_contact("Jane Doe", "555-5678");
    add_contact("Bob Smith", "555-9012");

    print_contacts();

    return 0;
}