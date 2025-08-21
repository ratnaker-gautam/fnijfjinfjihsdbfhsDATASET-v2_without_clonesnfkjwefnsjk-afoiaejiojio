//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 25
#define MAX_BUFFER 1024

struct email {
    char *from;
    char *to;
    char *subject;
    char *message;
};

int main(void) {
    struct email email;
    int sock, client_sock;
    socklen_t clnt_len = sizeof(struct sockaddr_in);
    char buffer[MAX_BUFFER];

    // Initialize email struct
    email.from = "happyperson@example.com";
    email.to = "grumpyperson@example.com";
    email.subject = "Hello! 🐰";
    email.message = "How are you doing today? 😊";

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    // Bind socket to address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening for incoming connections...\n");

    // Accept incoming connection
    client_sock = accept(sock, (struct sockaddr *)NULL, &clnt_len);
    if (client_sock < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Read email from client
    read(client_sock, buffer, MAX_BUFFER);
    printf("Received email from client:\n%s\n", buffer);

    // Send email to server
    send(client_sock, "250 Hello [127.0.0.1]", 12, 0);

    // Read email from server
    read(client_sock, buffer, MAX_BUFFER);
    printf("Received email from server:\n%s\n", buffer);

    // Send email to client
    send(client_sock, "250 OK [127.0.0.1]", 12, 0);

    // Close sockets
    close(sock);
    close(client_sock);

    return 0;
}