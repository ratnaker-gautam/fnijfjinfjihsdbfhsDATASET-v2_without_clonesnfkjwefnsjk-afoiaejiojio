//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25
#define MAX_LINE 1024

struct email {
    char *from;
    char *to;
    char *subject;
    char *message;
};

int main() {
    int sock;
    struct email email;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(1);
    }

    // Connect to the server
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = inet_addr("smtp.example.com")
    };
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect() failed");
        exit(1);
    }

    // Send the email
    email.from = "john@example.com";
    email.to = "jane@example.com";
    email.subject = "Hello, world!";
    email.message = "This is a test email.";

    char buffer[MAX_LINE];
    int len = snprintf(buffer, MAX_LINE, "FROM: <%s> TO: <%s> SUBJECT: <%s> MESSAGE: <%s>\r\n",
                         email.from, email.to, email.subject, email.message);

    send(sock, buffer, len, 0);

    // Receive the response
    char response[MAX_LINE];
    recv(sock, response, MAX_LINE, 0);

    // Print the response
    printf("Response: %s\n", response);

    // Close the socket
    close(sock);

    return 0;
}