//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 25
#define MAX_MESSAGE_LENGTH 1024

// Structure to hold the email message
struct email {
    char *from;
    char *to;
    char *subject;
    char *message;
};

// Function to send an email
void send_email(struct email *email) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set the IP address and port number
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = inet_addr("smtp.gmail.com")
    };

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    // Set the email message
    char message_buffer[MAX_MESSAGE_LENGTH];
    snprintf(message_buffer, sizeof(message_buffer), "%s\r\n%s\r\n%s", email->from, email->subject, email->message);

    // Send the email message
    send(sock, message_buffer, strlen(message_buffer), 0);

    // Close the socket
    close(sock);
}

int main() {
    // Create a new email message
    struct email email = {
        .from = "happy@example.com",
        .to = "joyful@example.com",
        .subject = "Happy email! 😊",
        .message = "Hello there, it's a beautiful day today! 🌞"
    };

    // Send the email
    send_email(&email);

    // Print a success message
    printf("Email sent successfully! 💌\n");

    return 0;
}