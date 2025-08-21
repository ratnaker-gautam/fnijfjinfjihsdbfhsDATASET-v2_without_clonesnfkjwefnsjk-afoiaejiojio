//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEMBERS 100
#define NAME_LENGTH 50
#define EMAIL_LENGTH 100

typedef struct Member {
    char name[NAME_LENGTH];
    char email[EMAIL_LENGTH];
} Member;

typedef struct MailingList {
    Member members[MAX_MEMBERS];
    int count;
} MailingList;

void initializeList(MailingList *list) {
    list->count = 0;
}

int addMember(MailingList *list, const char *name, const char *email) {
    if (list->count >= MAX_MEMBERS) {
        printf("Alas! The list is full, fair Juliet.\n");
        return 0;
    }
    
    strcpy(list->members[list->count].name, name);
    strcpy(list->members[list->count].email, email);
    list->count++;
    printf("O wondrous news! %s hath been welcomed among us.\n", name);
    return 1;
}

void viewMembers(const MailingList *list) {
    if (list->count == 0) {
        printf("Wherefore art thou, members? The list is but empty.\n");
        return;
    }

    printf("Behold! The list of members:\n");
    for (int i = 0; i < list->count; i++) {
        printf("Member %d: %s, Email: %s\n", i + 1, list->members[i].name, list->members[i].email);
    }
}

int removeMember(MailingList *list, const char *email) {
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->members[i].email, email) == 0) {
            printf("Hark! %s hath taken their leave from the list.\n", list->members[i].name);
            for (int j = i; j < list->count - 1; j++) {
                list->members[j] = list->members[j + 1];
            }
            list->count--;
            return 1;
        }
    }
    printf("O woe! No member with such an email found.\n");
    return 0;
}

void displayMenu() {
    printf("\nWhat light through yonder window breaks? Choose thy fate:\n");
    printf("1. Add a member\n");
    printf("2. View members\n");
    printf("3. Remove a member\n");
    printf("4. Exit\n");
}

int main() {
    MailingList list;
    initializeList(&list);

    int choice;
    char name[NAME_LENGTH];
    char email[EMAIL_LENGTH];

    while (1) {
        displayMenu();
        printf("Enter thy choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                printf("Enter thy name, fair member: ");
                scanf("%s", name);
                printf("Provide thy email, kind soul: ");
                scanf("%s", email);
                addMember(&list, name, email);
                break;
            case 2:
                viewMembers(&list);
                break;
            case 3:
                printf("To which email should we bid farewell? ");
                scanf("%s", email);
                removeMember(&list, email);
                break;
            case 4:
                printf("Farewell, kind spirits. Until we meet again.\n");
                exit(0);
            default:
                printf("What folly is this? Choose a valid option, dear friend.\n");
        }
    }

    return 0;
}