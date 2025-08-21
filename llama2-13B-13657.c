//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 25
#define MAX_MESSAGE_SIZE 1024

// Structure to hold the email message
typedef struct {
    char *from;
    char *to;
    char *subject;
    char *message;
} email_t;

// Function to send an email
void send_email(email_t *email) {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Set the address of the recipient
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = inet_addr("smtp.gmail.com")
    };

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error connecting to server");
        exit(1);
    }

    // Set the email message
    char message[MAX_MESSAGE_SIZE];
    snprintf(message, sizeof(message), "%s %s %s\n%s", email->from, email->subject, email->to, email->message);

    // Send the email
    send(sock, message, strlen(message), 0);

    // Close the socket
    close(sock);
}

int main() {
    // Get the email message from the user
    char from[100];
    char to[100];
    char subject[100];
    char message[100];

    printf("Enter the sender's email address: ");
    fgets(from, 100, stdin);

    printf("Enter the recipient's email address: ");
    fgets(to, 100, stdin);

    printf("Enter the subject of the email: ");
    fgets(subject, 100, stdin);

    printf("Enter the message of the email: ");
    fgets(message, 100, stdin);

    // Create an email structure
    email_t email = {
        .from = from,
        .to = to,
        .subject = subject,
        .message = message
    };

    // Send the email
    send_email(&email);

    return 0;
}