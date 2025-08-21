//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_NAME_LENGTH 50
#define MAX_NUMBERS_PER_CONTACT 5
#define MAX_CONTACTS 100

typedef struct contact {
    char name[MAX_NAME_LENGTH];
    int num_phone_numbers;
    char phone_numbers[MAX_NUMBERS_PER_CONTACT][20];
} Contact;

int main() {
    Contact contacts[MAX_CONTACTS];
    int num_contacts = 0;
    char input_buffer[100];
    char *token;
    int i;

    // Initialize all contacts to empty
    for (i = 0; i < MAX_CONTACTS; i++) {
        contacts[i].num_phone_numbers = 0;
        memset(contacts[i].phone_numbers, 0, sizeof(contacts[i].phone_numbers));
    }

    while (fgets(input_buffer, sizeof(input_buffer), stdin)!= NULL) {
        token = strtok(input_buffer, ":");
        if (token == NULL) {
            continue;
        }
        if (num_contacts >= MAX_CONTACTS) {
            printf("Error: Too many contacts.\n");
            exit(1);
        }
        strcpy(contacts[num_contacts].name, token);
        token = strtok(NULL, ":");
        while (token!= NULL) {
            if (contacts[num_contacts].num_phone_numbers >= MAX_NUMBERS_PER_CONTACT) {
                printf("Error: Too many phone numbers for contact.\n");
                exit(1);
            }
            strcpy(contacts[num_contacts].phone_numbers[contacts[num_contacts].num_phone_numbers], token);
            contacts[num_contacts].num_phone_numbers++;
            token = strtok(NULL, ":");
        }
        num_contacts++;
    }

    printf("Phone book:\n");
    for (i = 0; i < num_contacts; i++) {
        printf("%s:\n", contacts[i].name);
        for (int j = 0; j < contacts[i].num_phone_numbers; j++) {
            printf("\t%s\n", contacts[i].phone_numbers[j]);
        }
    }

    return 0;
}