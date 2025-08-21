//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_SIZE 100

typedef struct {
    char name[MAX_WORD_SIZE];
    char address[MAX_WORD_SIZE];
    char phone_number[MAX_WORD_SIZE];
} Contact;

typedef struct {
    Contact contacts[100];
    int num_contacts;
} ContactList;

// Function to parse a line of text and extract relevant information
void parse_line(char* line, Contact* contact) {
    char* word = strtok(line, " ");
    while (word!= NULL) {
        if (strcmp(word, "Name:") == 0) {
            strcpy(contact->name, strtok(NULL, " "));
        } else if (strcmp(word, "Address:") == 0) {
            strcpy(contact->address, strtok(NULL, " "));
        } else if (strcmp(word, "Phone Number:") == 0) {
            strcpy(contact->phone_number, strtok(NULL, " "));
        }
        word = strtok(NULL, " ");
    }
}

// Function to read a file and populate a contact list
void read_file(ContactList* contact_list, char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }
    char line[1000];
    Contact* contact = &(contact_list->contacts[0]);
    int num_contacts = 0;
    while (fgets(line, sizeof(line), file)!= NULL) {
        parse_line(line, contact);
        contact++;
        num_contacts++;
    }
    contact_list->num_contacts = num_contacts;
    fclose(file);
}

// Function to print the contents of a contact list
void print_contact_list(ContactList* contact_list) {
    printf("Name\tAddress\tPhone Number\n");
    for (int i = 0; i < contact_list->num_contacts; i++) {
        printf("%s\t%s\t%s\n", contact_list->contacts[i].name,
               contact_list->contacts[i].address,
               contact_list->contacts[i].phone_number);
    }
}

// Function to write a contact list to a file
void write_file(ContactList* contact_list, char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }
    for (int i = 0; i < contact_list->num_contacts; i++) {
        fprintf(file, "Name: %s\nAddress: %s\nPhone Number: %s\n",
                contact_list->contacts[i].name,
                contact_list->contacts[i].address,
                contact_list->contacts[i].phone_number);
    }
    fclose(file);
}

// Main function
int main() {
    ContactList contact_list;
    read_file(&contact_list, "contacts.txt");
    printf("Contact List:\n");
    print_contact_list(&contact_list);
    write_file(&contact_list, "contacts_output.txt");
    return 0;
}