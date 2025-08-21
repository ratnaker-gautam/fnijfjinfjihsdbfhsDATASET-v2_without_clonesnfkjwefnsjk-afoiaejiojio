//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: scientific
/*
 * Phone Book Program with Scientific Style
 *
 * This program demonstrates the use of the C preprocessor directives and the stdio library to create a phone book program with unique features.
 */

#define MAX_NAME_LEN 256
#define MAX_PHONE_NUM_LEN 20
#define MAX_ADDRESS_LEN 256

typedef struct {
    char name[MAX_NAME_LEN];
    char phone_number[MAX_PHONE_NUM_LEN];
    char address[MAX_ADDRESS_LEN];
} contact_t;

contact_t contacts[10];
int num_contacts = 0;

#define PROMPT_ENTRY "Enter name: "
#define PROMPT_PHONE_NUMBER "Enter phone number: "
#define PROMPT_ADDRESS "Enter address: "

void init_contacts() {
    int i;
    for (i = 0; i < 10; i++) {
        contacts[i].name[0] = '\0';
        contacts[i].phone_number[0] = '\0';
        contacts[i].address[0] = '\0';
    }
}

void add_contact(char *name, char *phone_number, char *address) {
    int i;
    for (i = 0; i < num_contacts; i++) {
        if (strcmp(contacts[i].name, name) == 0) {
            // Name already exists, print error message and return
            printf("Error: Name already exists in phone book.\n");
            return;
        }
    }
    // Name does not exist, add it to the array
    strcpy(contacts[num_contacts].name, name);
    strcpy(contacts[num_contacts].phone_number, phone_number);
    strcpy(contacts[num_contacts].address, address);
    num_contacts++;
}

void print_contacts() {
    int i;
    for (i = 0; i < num_contacts; i++) {
        printf("%d. %s %s %s\n", i + 1, contacts[i].name, contacts[i].phone_number, contacts[i].address);
    }
}

int main() {
    init_contacts();

    // Add contacts
    add_contact("John Doe", "555-1234", "123 Main St");
    add_contact("Jane Doe", "555-5678", "456 Elm St");
    add_contact("Bob Smith", "555-9012", "789 Oak St");

    // Print contacts
    print_contacts();

    return 0;
}