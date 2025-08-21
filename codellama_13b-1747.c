//Code Llama-13B DATASET v1.0 Category: Mailing list manager ; Style: artistic
// A unique C mailing list manager example program in an artistic style

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Struct to represent a mailing list member
typedef struct {
    char name[50];
    char email[50];
    int age;
} Member;

// Function to add a member to the mailing list
void addMember(Member *members, int *numMembers, char *name, char *email, int age) {
    // Check if the list is full
    if (*numMembers >= 100) {
        printf("Mailing list is full.\n");
        return;
    }

    // Add the member to the list
    strcpy(members[*numMembers].name, name);
    strcpy(members[*numMembers].email, email);
    members[*numMembers].age = age;
    *numMembers += 1;
}

// Function to remove a member from the mailing list
void removeMember(Member *members, int *numMembers, char *name) {
    // Check if the list is empty
    if (*numMembers == 0) {
        printf("Mailing list is empty.\n");
        return;
    }

    // Remove the member from the list
    for (int i = 0; i < *numMembers; i++) {
        if (strcmp(members[i].name, name) == 0) {
            memcpy(&members[i], &members[i + 1], sizeof(Member) * (*numMembers - i - 1));
            *numMembers -= 1;
            break;
        }
    }
}

// Function to display the mailing list
void displayList(Member *members, int numMembers) {
    // Check if the list is empty
    if (numMembers == 0) {
        printf("Mailing list is empty.\n");
        return;
    }

    // Display the list
    for (int i = 0; i < numMembers; i++) {
        printf("%s (%s, %d)\n", members[i].name, members[i].email, members[i].age);
    }
}

int main() {
    // Create an array of Member structs
    Member members[100];
    int numMembers = 0;

    // Add some members to the list
    addMember(members, &numMembers, "John Doe", "johndoe@example.com", 35);
    addMember(members, &numMembers, "Jane Doe", "janedoe@example.com", 37);
    addMember(members, &numMembers, "Bob Smith", "bobsmith@example.com", 42);

    // Remove a member from the list
    removeMember(members, &numMembers, "John Doe");

    // Display the list
    displayList(members, numMembers);

    return 0;
}