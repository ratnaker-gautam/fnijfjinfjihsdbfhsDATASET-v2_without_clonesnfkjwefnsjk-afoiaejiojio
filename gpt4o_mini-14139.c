//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_MAILS 100
#define MAX_SUBJECT_LENGTH 100
#define MAX_BODY_LENGTH 500
#define USERNAME_LENGTH 30
#define EMAIL_LENGTH 50

// Structure to represent a mail
typedef struct {
    char sender[EMAIL_LENGTH];
    char recipient[EMAIL_LENGTH];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
} Mail;

// Structure to represent an email client
typedef struct {
    Mail inbox[MAX_MAILS];
    int mail_count;
    char username[USERNAME_LENGTH];
} EmailClient;

// Function prototypes
void initialize_client(EmailClient *client, const char *username);
void display_menu();
void send_mail(EmailClient *client);
void receive_mail(EmailClient *client);
void view_inbox(EmailClient *client);
void clear_input_buffer();

// Main function
int main() {
    EmailClient medieval_client;
    char username[USERNAME_LENGTH];

    printf("Hail, noble user! Pray, what is thy name? ");
    fgets(username, USERNAME_LENGTH, stdin);
    username[strcspn(username, "\n")] = 0; // Remove newline character
    initialize_client(&medieval_client, username);

    int choice;
    do {
        display_menu();
        printf("Choose thy action (1-4): ");
        scanf("%d", &choice);
        clear_input_buffer();

        switch (choice) {
            case 1:
                send_mail(&medieval_client);
                break;
            case 2:
                receive_mail(&medieval_client);
                break;
            case 3:
                view_inbox(&medieval_client);
                break;
            case 4:
                printf("Farewell, noble user! Until we meet again.\n");
                break;
            default:
                printf("Unrecognized choice, thou art but a peasant!\n");
                break;
        }
    } while (choice != 4);

    return 0;
}

// Initialize the email client
void initialize_client(EmailClient *client, const char *username) {
    client->mail_count = 0;
    strncpy(client->username, username, USERNAME_LENGTH);
    printf("Welcome, %s! Thy email client is now ready.\n", client->username);
}

// Display the menu for the email client
void display_menu() {
    printf("\n=========== Medieval Email Client ===========\n");
    printf("1. Send a mail\n");
    printf("2. Receive a mail\n");
    printf("3. View inbox\n");
    printf("4. Quit\n");
    printf("==============================================\n");
}

// Send a mail
void send_mail(EmailClient *client) {
    if (client->mail_count >= MAX_MAILS) {
        printf("Alas, thy inbox is full! Cannot send more mails.\n");
        return;
    }

    Mail new_mail;
    printf("To whom wouldst thou send this mail? ");
    fgets(new_mail.recipient, EMAIL_LENGTH, stdin);
    new_mail.recipient[strcspn(new_mail.recipient, "\n")] = 0; // Remove newline

    printf("What is the subject of thy message? ");
    fgets(new_mail.subject, MAX_SUBJECT_LENGTH, stdin);
    new_mail.subject[strcspn(new_mail.subject, "\n")] = 0; // Remove newline

    printf("Compose thy message:\n");
    fgets(new_mail.body, MAX_BODY_LENGTH, stdin);
    new_mail.body[strcspn(new_mail.body, "\n")] = 0; // Remove newline

    strncpy(new_mail.sender, client->username, EMAIL_LENGTH);
    client->inbox[client->mail_count++] = new_mail;

    printf("Thy mail hath been sent! Huzzah!\n");
}

// Simulated function for receiving a mail
void receive_mail(EmailClient *client) {
    if (client->mail_count == 0) {
        printf("Thou hast no mails to receive! \n");
        return;
    }

    printf("Receiving thy mails...\n");
    for (int i = 0; i < client->mail_count; i++) {
        printf("Mail %d:\n", i + 1);
        printf("From: %s\n", client->inbox[i].sender);
        printf("To: %s\n", client->inbox[i].recipient);
        printf("Subject: %s\n", client->inbox[i].subject);
        printf("Body: %s\n\n", client->inbox[i].body);
    }
}

// View inbox mails
void view_inbox(EmailClient *client) {
    if (client->mail_count == 0) {
        printf("Alas, thy inbox is empty!\n");
        return;
    }

    printf("Thy inbox hath the following letters:\n");
    for (int i = 0; i < client->mail_count; i++) {
        printf("Mail %d: From %s, Subject: %s\n", i + 1, client->inbox[i].sender, client->inbox[i].subject);
    }
}

// Clear the input buffer before input operation
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}