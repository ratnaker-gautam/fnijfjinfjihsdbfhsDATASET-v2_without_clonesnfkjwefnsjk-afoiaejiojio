//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: Romeo and Juliet
// A star-crossed love story for the ages

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the Montagues and Capulets
typedef struct {
    char name[50];
    char number[20];
} Person;

Person Montagues[] = {
    {"Romeo", "555-1212"},
    {"Juliet", "555-1313"},
    {"Tybalt", "555-1414"},
    {"Lady Montague", "555-1515"},
    {"Lord Montague", "555-1616"}
};

Person Capulets[] = {
    {"Paris", "555-2121"},
    {"Mercutio", "555-2222"},
    {"Benvolio", "555-2323"},
    {"Lady Capulet", "555-2424"},
    {"Lord Capulet", "555-2525"}
};

// Function to print a phone book entry
void print_entry(Person *person) {
    printf("%s: %s\n", person->name, person->number);
}

// Function to find a person in a phone book
Person *find_person(char *name, Person *phone_book, int size) {
    for (int i = 0; i < size; i++) {
        if (strcmp(name, phone_book[i].name) == 0) {
            return &phone_book[i];
        }
    }
    return NULL;
}

int main() {
    // Set the stage
    printf("Wherefore art thou, Romeo?\n");

    // Find Romeo in the phone book
    Person *romeo = find_person("Romeo", Montagues, sizeof(Montagues) / sizeof(Person));
    if (romeo == NULL) {
        printf("Romeo is not in the phone book!\n");
        return 1;
    }

    // Find Juliet in the phone book
    Person *juliet = find_person("Juliet", Capulets, sizeof(Capulets) / sizeof(Person));
    if (juliet == NULL) {
        printf("Juliet is not in the phone book!\n");
        return 1;
    }

    // Print their phone numbers
    printf("Romeo's number: %s\n", romeo->number);
    printf("Juliet's number: %s\n", juliet->number);

    // Forbidden love
    printf("But, soft! What light through yonder window breaks?\n");
    printf("It is the east, and Juliet is the sun.\n");

    // They exchange phone numbers
    char temp[20];
    strcpy(temp, romeo->number);
    strcpy(romeo->number, juliet->number);
    strcpy(juliet->number, temp);

    // Fate takes its course
    printf("But, lo! Romeo is dead.\n");
    printf("Juliet, follow thy lover.\n");

    // Print their final phone numbers
    printf("Romeo's final number: %s\n", romeo->number);
    printf("Juliet's final number: %s\n");

    return 0;
}