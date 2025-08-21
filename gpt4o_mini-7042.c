//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EMAILS 100
#define EMAIL_LENGTH 256
#define NAME_LENGTH 50
#define SUBJECT_LENGTH 100

typedef struct {
    char sender[NAME_LENGTH];
    char receiver[NAME_LENGTH];
    char subject[SUBJECT_LENGTH];
    char body[EMAIL_LENGTH];
    time_t timestamp;
} Email;

struct EmailSystem {
    Email sentEmails[MAX_EMAILS];
    Email receivedEmails[MAX_EMAILS];
    int sentCount;
    int receivedCount;
};

void initEmailSystem(struct EmailSystem* system) {
    system->sentCount = 0;
    system->receivedCount = 0;
}

void sendEmail(struct EmailSystem* system, const char* sender, const char* receiver, const char* subject, const char* body) {
    if (system->sentCount < MAX_EMAILS) {
        strcpy(system->sentEmails[system->sentCount].sender, sender);
        strcpy(system->sentEmails[system->sentCount].receiver, receiver);
        strcpy(system->sentEmails[system->sentCount].subject, subject);
        strcpy(system->sentEmails[system->sentCount].body, body);
        system->sentEmails[system->sentCount].timestamp = time(NULL);
        system->sentCount++;
        printf("Email sent successfully to %s.\n", receiver);
    } else {
        printf("Email system is full. Cannot send more emails.\n");
    }
}

void receiveEmail(struct EmailSystem* system, const char* sender, const char* receiver, const char* subject, const char* body) {
    if (system->receivedCount < MAX_EMAILS) {
        strcpy(system->receivedEmails[system->receivedCount].sender, sender);
        strcpy(system->receivedEmails[system->receivedCount].receiver, receiver);
        strcpy(system->receivedEmails[system->receivedCount].subject, subject);
        strcpy(system->receivedEmails[system->receivedCount].body, body);
        system->receivedEmails[system->receivedCount].timestamp = time(NULL);
        system->receivedCount++;
        printf("Email received successfully from %s.\n", sender);
    } else {
        printf("Email system is full. Cannot receive more emails.\n");
    }
}

void viewSentEmails(struct EmailSystem* system) {
    printf("\n--- Sent Emails ---\n");
    for (int i = 0; i < system->sentCount; i++) {
        printf("Email %d:\n", i + 1);
        printf("From: %s\n", system->sentEmails[i].sender);
        printf("To: %s\n", system->sentEmails[i].receiver);
        printf("Subject: %s\n", system->sentEmails[i].subject);
        printf("Body: %s\n", system->sentEmails[i].body);
        printf("Timestamp: %s\n\n", ctime(&system->sentEmails[i].timestamp));
    }
}

void viewReceivedEmails(struct EmailSystem* system) {
    printf("\n--- Received Emails ---\n");
    for (int i = 0; i < system->receivedCount; i++) {
        printf("Email %d:\n", i + 1);
        printf("From: %s\n", system->receivedEmails[i].sender);
        printf("To: %s\n", system->receivedEmails[i].receiver);
        printf("Subject: %s\n", system->receivedEmails[i].subject);
        printf("Body: %s\n", system->receivedEmails[i].body);
        printf("Timestamp: %s\n\n", ctime(&system->receivedEmails[i].timestamp));
    }
}

int main() {
    struct EmailSystem emailSystem;
    initEmailSystem(&emailSystem);

    char command[10];
    while (1) {
        printf("Enter command (send/viewSent/viewReceived/exit): ");
        scanf("%s", command);

        if (strcmp(command, "send") == 0) {
            char sender[NAME_LENGTH], receiver[NAME_LENGTH], subject[SUBJECT_LENGTH], body[EMAIL_LENGTH];
            printf("Enter sender name: ");
            scanf("%s", sender);
            printf("Enter receiver name: ");
            scanf("%s", receiver);
            printf("Enter subject: ");
            scanf("%s", subject);
            printf("Enter body: ");
            getchar(); // consume newline
            fgets(body, EMAIL_LENGTH, stdin);
            body[strcspn(body, "\n")] = 0; // remove newline
            sendEmail(&emailSystem, sender, receiver, subject, body);
        } else if (strcmp(command, "viewSent") == 0) {
            viewSentEmails(&emailSystem);
        } else if (strcmp(command, "viewReceived") == 0) {
            viewReceivedEmails(&emailSystem);
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Unknown command. Try again.\n");
        }
    }

    return 0;
}