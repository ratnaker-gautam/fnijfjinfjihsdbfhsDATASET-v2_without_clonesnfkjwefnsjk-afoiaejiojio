//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25

struct email {
    char *from;
    char *to;
    char *subject;
    char *message;
};

int main() {
    int sock;
    struct email email;

    // Connect to the server
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the email structure
    email.from = "you@example.com";
    email.to = "me@example.com";
    email.subject = "Hello from the email client!";
    email.message = "This is a test email.";

    // Send the email
    if (sendmail(sock, email.from, email.to, email.subject, email.message) < 0) {
        perror("sendmail failed");
        exit(1);
    }

    // Print a success message
    printf("Email sent successfully!\n");

    // Close the socket
    close(sock);

    return 0;
}

int sendmail(int sock, char *from, char *to, char *subject, char *message) {
    // Build the email message
    char buffer[1024];
    sprintf(buffer, "FROM: %s\r\nTO: %s\r\nSUBJECT: %s\r\nMESSAGE: %s\r\n\r\n%s",
            from, to, subject, message, message);

    // Send the email message
    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("send failed");
        exit(1);
    }

    return 0;
}