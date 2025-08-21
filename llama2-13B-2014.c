//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <arpa/nameser.h>
#include <resolv.h>
#include <unistd.h>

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

    // Initialize email
    email.from = "relax@example.com";
    email.to = "chill@example.com";
    email.subject = "Hey, what's up?";
    email.message = "Just wanted to say hi! 😊";

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Connect to the server
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    // Send email
    char buffer[MAX_LINE];
    snprintf(buffer, MAX_LINE, "FROM: %s\r\nTO: %s\r\nSUBJECT: %s\r\nMESSAGE: %s\r\n\r\n",
             email.from, email.to, email.subject, email.message);
    send(sock, buffer, strlen(buffer), 0);

    // Receive email
    char line[MAX_LINE];
    while (recv(sock, line, MAX_LINE, 0) > 0) {
        printf("%s\n", line);
    }

    // Close socket
    close(sock);

    return 0;
}