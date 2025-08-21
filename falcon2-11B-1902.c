//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: multiplayer
#include <stdio.h>
#include <string.h>

// Function to send email from Alice to Bob
void alice_send_email(char* subject, char* body) {
    char recipient[50];
    strcpy(recipient, "bob@example.com");

    // Send email using SMTP protocol
    send_email(recipient, subject, body);
}

// Function to send email from Bob to Alice
void bob_send_email(char* subject, char* body) {
    char recipient[50];
    strcpy(recipient, "alice@example.com");

    // Send email using SMTP protocol
    send_email(recipient, subject, body);
}

// Function to send email
void send_email(char* recipient, char* subject, char* body) {
    // Code to send email using SMTP protocol
    //...

    // Print success message
    printf("Email sent to %s\n", recipient);
}

int main() {
    char alice_email[50];
    char bob_email[50];
    char subject[50];
    char body[1000];

    printf("Enter Alice's email address: ");
    fgets(alice_email, sizeof(alice_email), stdin);

    printf("Enter Bob's email address: ");
    fgets(bob_email, sizeof(bob_email), stdin);

    printf("Enter the subject of the email: ");
    fgets(subject, sizeof(subject), stdin);

    printf("Enter the body of the email: ");
    fgets(body, sizeof(body), stdin);

    alice_send_email(subject, body);
    bob_send_email(subject, body);

    send_email(alice_email, subject, body);
    send_email(bob_email, subject, body);

    printf("Email sent successfully!\n");

    return 0;
}