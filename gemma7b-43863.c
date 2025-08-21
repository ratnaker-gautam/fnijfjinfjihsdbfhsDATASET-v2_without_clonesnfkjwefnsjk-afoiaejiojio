//Gemma-7B DATASET v1.0 Category: Mailing list manager ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>

#define MAX_MEMBERS 100

typedef struct Member {
    char name[50];
    char email[50];
    struct Member* next;
} Member;

Member* insertMember(Member* head) {
    Member* newMember = (Member*)malloc(sizeof(Member));
    printf("Enter member name: ");
    scanf("%s", newMember->name);
    printf("Enter member email: ");
    scanf("%s", newMember->email);

    if (head == NULL) {
        head = newMember;
    } else {
        newMember->next = head;
        head = newMember;
    }

    return head;
}

void printMembers(Member* head) {
    while (head) {
        printf("%s (email: %s)\n", head->name, head->email);
        head = head->next;
    }
}

int main() {
    Member* head = NULL;

    while (1) {
        printf("1. Insert Member\n");
        printf("2. Print Members\n");
        printf("Enter your choice: ");
        int choice = scanf("%d");

        switch (choice) {
            case 1:
                head = insertMember(head);
                break;
            case 2:
                printMembers(head);
                break;
            default:
                break;
        }
    }

    return 0;
}