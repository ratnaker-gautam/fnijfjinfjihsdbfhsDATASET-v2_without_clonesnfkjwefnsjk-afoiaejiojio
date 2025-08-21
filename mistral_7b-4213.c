//MISTRAL-7B DATASET v1.0 Category: Searching algorithm ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char last_name[30];
    char first_name[30];
    char phone_number[20];
} Contact;

int binary_search(Contact contacts[], int low, int high, char target[]) {
    int mid;

    while (low <= high) {
        mid = (low + high) / 2;

        if (strcmp(contacts[mid].last_name, target) < 0) {
            low = mid + 1;
        } else if (strcmp(contacts[mid].last_name, target) > 0) {
            high = mid - 1;
        } else {
            return mid;
        }
    }

    return -1;
}

void print_contact(Contact contact) {
    printf("%s %s - %s\n", contact.last_name, contact.first_name, contact.phone_number);
}

int main() {
    Contact phonebook[1000];
    int num_contacts = 0;
    char search_name[30];
    int search_index;

    while (num_contacts < 1000 && fgets(phonebook[num_contacts].last_name, sizeof(phonebook[num_contacts].last_name), stdin) != NULL) {
        sscanf(stdin, "%s %s %s", phonebook[num_contacts].last_name, phonebook[num_contacts].first_name, phonebook[num_contacts].phone_number);

        // Convert input to lowercase
        for (int i = 0; phonebook[num_contacts].last_name[i] != '\0'; i++) {
            phonebook[num_contacts].last_name[i] = tolower(phonebook[num_contacts].last_name[i]);
        }

        num_contacts++;
    }

    printf("Enter last name to search for: ");
    fgets(search_name, sizeof(search_name), stdin);

    // Remove newline character from input
    search_name[strcspn(search_name, "\n")] = '\0';

    search_index = binary_search(phonebook, 0, num_contacts - 1, search_name);

    if (search_index != -1) {
        print_contact(phonebook[search_index]);
    } else {
        printf("Contact not found.\n");
    }

    return 0;
}