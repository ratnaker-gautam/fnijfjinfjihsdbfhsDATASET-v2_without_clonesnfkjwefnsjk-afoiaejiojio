//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/select.h>

#define MAX_MESSAGE_LENGTH 512
#define MAX_USERNAME_LENGTH 32
#define MAX_PASSWORD_LENGTH 32

struct email {
    char *from;
    char *to;
    char *subject;
    char *message;
};

int main(void) {
    struct email email;
    int sock;
    socklen_t address_len = sizeof(struct sockaddr_in);
    struct sockaddr_in server_addr;
    char buffer[4096];

    // Initialize email struct
    email.from = "john.doe@example.com";
    email.to = "jane.doe@example.com";
    email.subject = "Hello from C!";
    email.message = "This is the first email sent from C!";

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port of server
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("192.168.1.100");
    server_addr.sin_port = htons(25);

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, address_len) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    // Send email
    send(sock, email.message, strlen(email.message), 0);

    // Receive response
    recv(sock, buffer, 4096, 0);

    // Print received message
    printf("Received message: %s\n", buffer);

    // Close socket and exit
    close(sock);
    exit(EXIT_SUCCESS);
}