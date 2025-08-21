//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Structure to represent a mailing list member
typedef struct {
    char name[100];
    char email[100];
} Member;

// Structure to represent a mailing list
typedef struct {
    int num_members;
    Member members[100];
} List;

// Function to add a member to the mailing list
void add_member(List* list, char* name, char* email) {
    if (list->num_members == 100) {
        fprintf(stderr, "Mailing list is full\n");
        return;
    }

    strcpy(list->members[list->num_members].name, name);
    strcpy(list->members[list->num_members].email, email);

    list->num_members++;
}

// Function to remove a member from the mailing list
void remove_member(List* list, int index) {
    if (index < 0 || index >= list->num_members) {
        fprintf(stderr, "Invalid member index\n");
        return;
    }

    memmove(&list->members[index], &list->members[index + 1], (list->num_members - index - 1) * sizeof(Member));
    list->num_members--;
}

// Function to display the mailing list
void display_list(List* list) {
    int i;
    for (i = 0; i < list->num_members; i++) {
        printf("%s: %s\n", list->members[i].name, list->members[i].email);
    }
}

int main() {
    List list;
    memset(&list, 0, sizeof(List));

    add_member(&list, "John Doe", "john.doe@example.com");
    add_member(&list, "Jane Smith", "jane.smith@example.com");

    display_list(&list);

    remove_member(&list, 0);
    display_list(&list);

    return 0;
}