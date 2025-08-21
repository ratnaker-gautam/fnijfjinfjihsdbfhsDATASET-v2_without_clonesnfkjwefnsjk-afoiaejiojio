//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 25
#define MAX_LINE 1024

struct email {
    char *from;
    char *to;
    char *subject;
    char *message;
};

int main(void) {
    struct email email;
    int sock, port;
    sock = socket(AF_INET, SOCK_STREAM, 0);
    port = PORT;

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&port, sizeof(port)) < 0) {
        perror("connect failed");
        exit(1);
    }

    // Send the email
    email.from = "you@example.com";
    email.to = "recipient@example.com";
    email.subject = "Test email";
    email.message = "This is a test email sent using the standalone C email client.";

    send(sock, email.from, strlen(email.from), 0);
    send(sock, email.to, strlen(email.to), 0);
    send(sock, email.subject, strlen(email.subject), 0);
    send(sock, email.message, strlen(email.message), 0);

    // Receive the response
    char buffer[MAX_LINE];
    recv(sock, buffer, MAX_LINE, 0);

    // Print the response
    printf("Received response: %s\n", buffer);

    // Close the socket
    close(sock);

    return 0;
}