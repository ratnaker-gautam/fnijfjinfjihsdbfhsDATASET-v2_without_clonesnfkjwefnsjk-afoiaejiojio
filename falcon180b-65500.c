//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_RECIPIENTS 1000
#define MAX_EMAIL_LENGTH 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char email[MAX_EMAIL_LENGTH];
    char name[MAX_NAME_LENGTH];
} recipient;

int recipient_count = 0;
recipient recipients[MAX_RECIPIENTS];

void add_recipient() {
    printf("Enter recipient email: ");
    scanf("%s", recipients[recipient_count].email);
    printf("Enter recipient name: ");
    scanf("%s", recipients[recipient_count].name);
    recipient_count++;
}

void send_email(char* subject, char* body) {
    printf("Sending email to %d recipients...\n", recipient_count);
    for (int i = 0; i < recipient_count; i++) {
        printf("Sending email to %s (%s)\n", recipients[i].name, recipients[i].email);
    }
}

int main() {
    printf("Welcome to the Mailing List Manager 3000!\n");
    
    while (1) {
        printf("\n");
        printf("1. Add recipient\n");
        printf("2. Send email\n");
        printf("3. Exit\n");
        printf("\n");
        
        int choice;
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                add_recipient();
                break;
            case 2:
                char subject[MAX_EMAIL_LENGTH];
                char body[MAX_EMAIL_LENGTH];
                
                printf("Enter email subject: ");
                scanf("%s", subject);
                printf("Enter email body: ");
                scanf("%s", body);
                
                send_email(subject, body);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
    
    return 0;
}