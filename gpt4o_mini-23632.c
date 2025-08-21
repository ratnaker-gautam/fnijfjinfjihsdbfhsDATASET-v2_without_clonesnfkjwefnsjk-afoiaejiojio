//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEMBERS 100
#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Member;

typedef struct {
    Member members[MAX_MEMBERS];
    int count;
} MailingList;

void initializeList(MailingList *list) {
    list->count = 0;
}

void addMember(MailingList *list) {
    if (list->count >= MAX_MEMBERS) {
        printf("Mailing list is full! Cannot add more members.\n");
        return;
    }
    
    Member newMember;
    printf("Enter name of the new member: ");
    fgets(newMember.name, MAX_NAME_LENGTH, stdin);
    newMember.name[strcspn(newMember.name, "\n")] = 0; // Remove newline
    
    printf("Enter email of the new member: ");
    fgets(newMember.email, MAX_EMAIL_LENGTH, stdin);
    newMember.email[strcspn(newMember.email, "\n")] = 0; // Remove newline
    
    list->members[list->count++] = newMember;
    printf("Member %s added successfully!\n", newMember.name);
}

void displayMembers(const MailingList *list) {
    if (list->count == 0) {
        printf("No members in the mailing list.\n");
        return;
    }
    
    printf("\nMailing List Members:\n");
    for (int i = 0; i < list->count; i++) {
        printf("Member %d: %s <%s>\n", i + 1, list->members[i].name, list->members[i].email);
    }
}

void removeMember(MailingList *list) {
    if (list->count == 0) {
        printf("No members in the mailing list to remove.\n");
        return;
    }
    
    displayMembers(list);
    int index;
    printf("Enter the index of the member to remove (1 to %d): ", list->count);
    scanf("%d", &index);
    getchar(); // Clear the newline character left in the buffer
    
    if (index < 1 || index > list->count) {
        printf("Invalid index!\n");
        return;
    }
    
    for (int i = index - 1; i < list->count - 1; i++) {
        list->members[i] = list->members[i + 1];
    }
    list->count--;
    printf("Member removed successfully!\n");
}

void saveListToFile(const MailingList *list) {
    FILE *file = fopen("mailing_list.txt", "w");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }
    
    for (int i = 0; i < list->count; i++) {
        fprintf(file, "%s <%s>\n", list->members[i].name, list->members[i].email);
    }
    fclose(file);
    printf("Mailing list saved to mailing_list.txt.\n");
}

void loadListFromFile(MailingList *list) {
    FILE *file = fopen("mailing_list.txt", "r");
    if (!file) {
        printf("No existing mailing list found.\n");
        return;
    }
    
    initializeList(list);
    while (fscanf(file, "%49[^<]<%99[^\n]\n", list->members[list->count].name, list->members[list->count].email) == 2) {
        list->count++;
        if (list->count >= MAX_MEMBERS) {
            printf("Reached maximum members while loading from file.\n");
            break;
        }
    }
    fclose(file);
    printf("Mailing list loaded from mailing_list.txt.\n");
}

int main() {
    MailingList myList;
    initializeList(&myList);
    loadListFromFile(&myList);

    int choice;
    do {
        printf("\n==== Mailing List Manager ====\n");
        printf("1. Add Member\n");
        printf("2. Display Members\n");
        printf("3. Remove Member\n");
        printf("4. Save List to File\n");
        printf("5. Load List from File\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // Clear newline character from buffer

        switch (choice) {
            case 1:
                addMember(&myList);
                break;
            case 2:
                displayMembers(&myList);
                break;
            case 3:
                removeMember(&myList);
                break;
            case 4:
                saveListToFile(&myList);
                break;
            case 5:
                loadListFromFile(&myList);
                break;
            case 0:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}