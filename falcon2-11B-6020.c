//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    char email[100];
    char phone[15];
} Contact;

typedef struct {
    Contact contacts[100];
    int num_contacts;
} MailingList;

void add_contact(MailingList *ml, const char *name, const char *email, const char *phone) {
    Contact new_contact;
    strcpy(new_contact.name, name);
    strcpy(new_contact.email, email);
    strcpy(new_contact.phone, phone);
    
    if (ml->num_contacts < 100) {
        ml->contacts[ml->num_contacts] = new_contact;
        ml->num_contacts++;
    } else {
        printf("Mailing list is full\n");
    }
}

void remove_contact(MailingList *ml, const char *name) {
    int i;
    for (i = 0; i < ml->num_contacts; i++) {
        if (strcmp(ml->contacts[i].name, name) == 0) {
            strcpy(ml->contacts[i].name, "");
            strcpy(ml->contacts[i].email, "");
            strcpy(ml->contacts[i].phone, "");
            
            for (i = i + 1; i < ml->num_contacts; i++) {
                ml->contacts[i-1] = ml->contacts[i];
            }
            ml->num_contacts--;
            return;
        }
    }
    printf("Contact not found\n");
}

void display_contacts(MailingList *ml) {
    int i;
    printf("Mailing List\n");
    for (i = 0; i < ml->num_contacts; i++) {
        printf("Name: %s, Email: %s, Phone: %s\n", ml->contacts[i].name, ml->contacts[i].email, ml->contacts[i].phone);
    }
}

int main() {
    MailingList ml;
    memset(&ml, 0, sizeof(MailingList));
    ml.num_contacts = 0;
    
    add_contact(&ml, "John Doe", "johndoe@example.com", "1234567890");
    add_contact(&ml, "Jane Doe", "janedoe@example.com", "9876543210");
    
    display_contacts(&ml);
    
    remove_contact(&ml, "Jane Doe");
    
    display_contacts(&ml);
    
    return 0;
}