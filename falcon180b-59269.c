//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_EMAILS 1000
#define MAX_NAME_LENGTH 100
#define MAX_EMAIL_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} Subscriber;

Subscriber subscribers[MAX_EMAILS];
int num_subscribers = 0;

void addSubscriber() {
    if(num_subscribers >= MAX_EMAILS) {
        printf("Error: Mailing list is full.\n");
        return;
    }

    printf("Enter your name: ");
    scanf("%s", subscribers[num_subscribers].name);

    printf("Enter your email: ");
    scanf("%s", subscribers[num_subscribers].email);

    num_subscribers++;

    printf("Subscriber added successfully!\n");
}

void removeSubscriber() {
    int index;

    printf("Enter the index of the subscriber you want to remove: ");
    scanf("%d", &index);

    if(index < 0 || index >= num_subscribers) {
        printf("Error: Subscriber not found.\n");
        return;
    }

    num_subscribers--;

    for(int i = index; i < num_subscribers; i++) {
        strcpy(subscribers[i].name, subscribers[i+1].name);
        strcpy(subscribers[i].email, subscribers[i+1].email);
    }

    printf("Subscriber removed successfully!\n");
}

void sendEmail() {
    printf("Enter the subject of the email: ");
    char subject[MAX_NAME_LENGTH];
    scanf("%s", subject);

    printf("Enter the message of the email: ");
    char message[MAX_NAME_LENGTH];
    scanf("%s", message);

    for(int i = 0; i < num_subscribers; i++) {
        printf("Sending email to %s (%s)...\n", subscribers[i].name, subscribers[i].email);
        //TODO: implement sending email functionality
    }
}

int main() {
    int choice;

    do {
        printf("Medieval Mailing List Manager\n");
        printf("1. Add subscriber\n");
        printf("2. Remove subscriber\n");
        printf("3. Send email\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                addSubscriber();
                break;
            case 2:
                removeSubscriber();
                break;
            case 3:
                sendEmail();
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while(choice!= 4);

    return 0;
}