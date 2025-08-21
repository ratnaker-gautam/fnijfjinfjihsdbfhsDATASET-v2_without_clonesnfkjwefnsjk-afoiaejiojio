//Falcon-180B DATASET v1.0 Category: Email Client ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 1000

typedef struct {
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(char* subject, char* body) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Maximum number of emails reached.\n");
        return;
    }
    strcpy(emails[num_emails].subject, subject);
    strcpy(emails[num_emails].body, body);
    num_emails++;
}

void delete_email(int index) {
    if (index >= num_emails || index < 0) {
        printf("Error: Invalid email index.\n");
        return;
    }
    num_emails--;
    for (int i = index; i < num_emails; i++) {
        emails[i] = emails[i+1];
    }
}

void read_email(int index) {
    if (index >= num_emails || index < 0) {
        printf("Error: Invalid email index.\n");
        return;
    }
    printf("Subject: %s\n", emails[index].subject);
    printf("Body:\n%s\n", emails[index].body);
}

void main() {
    add_email("Rebuilding Society", "In a world devastated by nuclear war, we must band together to rebuild civilization. We need skilled individuals in all areas, from construction to medicine. If you have any relevant skills, please respond to this email.");
    add_email("Mutant Threat", "Reports have been coming in of mutated creatures roaming the wasteland. These creatures pose a significant threat to our survival. We need volunteers to help track them down and eliminate them.");
    add_email("Food Shortage", "Our food supplies are running low. We need to find new sources of food or risk starvation. If you have any ideas or leads, please let us know.");
    while (1) {
        printf("Welcome to your email inbox.\n");
        printf("1. Read an email\n");
        printf("2. Delete an email\n");
        printf("3. Exit\n");
        int choice;
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter email index: ");
                int index;
                scanf("%d", &index);
                read_email(index);
                break;
            case 2:
                printf("Enter email index: ");
                int index2;
                scanf("%d", &index2);
                delete_email(index2);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
}