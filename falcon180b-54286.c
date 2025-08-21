//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIST_SIZE 1000
#define MAX_EMAIL_LENGTH 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} contact;

int main() {
    FILE *file;
    contact list[MAX_LIST_SIZE];
    int num_contacts = 0;
    char input[100];
    char delimiter = ',';

    // Open input file
    file = fopen("contacts.csv", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    // Read in contacts from file
    while (fgets(input, sizeof(input), file)!= NULL) {
        if (num_contacts >= MAX_LIST_SIZE) {
            printf("Error: list is full.\n");
            return 1;
        }
        int i = 0;
        while (input[i]!= delimiter) {
            list[num_contacts].name[i] = input[i];
            i++;
        }
        list[num_contacts].name[i] = '\0';
        i++;
        while (input[i]!= '\n' && input[i]!= '\r') {
            list[num_contacts].email[i - 1] = input[i];
            i++;
        }
        list[num_contacts].email[i - 1] = '\0';
        num_contacts++;
    }

    // Close input file
    fclose(file);

    // Sort list by name
    for (int i = 0; i < num_contacts - 1; i++) {
        for (int j = i + 1; j < num_contacts; j++) {
            if (strcmp(list[i].name, list[j].name) > 0) {
                contact temp = list[i];
                list[i] = list[j];
                list[j] = temp;
            }
        }
    }

    // Print list
    printf("Name\tEmail\n");
    for (int i = 0; i < num_contacts; i++) {
        printf("%s\t%s\n", list[i].name, list[i].email);
    }

    // Save list to output file
    file = fopen("sorted_contacts.csv", "w");
    if (file == NULL) {
        printf("Error creating file.\n");
        return 1;
    }
    for (int i = 0; i < num_contacts; i++) {
        fprintf(file, "%s,%s\n", list[i].name, list[i].email);
    }
    fclose(file);

    return 0;
}