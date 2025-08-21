//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25
#define MAX_EMAIL_SIZE 5000

typedef struct {
    char *email_address;
    char *subject;
    char *message;
} email_t;

int main(void) {
    int sock, client_sock, ret;
    socklen_t clnt_len = sizeof(struct sockaddr_in);
    struct sockaddr_in server_addr, client_addr;
    email_t email;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening for incoming connections...\n");

    while (1) {
        // Accept incoming connection
        client_sock = accept(sock, (struct sockaddr *)&client_addr, &clnt_len);
        if (client_sock < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Read email from client
        ret = recv(client_sock, (char *)&email, sizeof(email_t), 0);
        if (ret < 0) {
            perror("receive failed");
            exit(EXIT_FAILURE);
        }

        // Send email to server
        ret = send(sock, (char *)&email, sizeof(email_t), 0);
        if (ret < 0) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }

        // Print received email
        printf("Received email from %s with subject %s and message %s\n",
               email.email_address, email.subject, email.message);

        // Close sockets
        close(sock);
        close(client_sock);
    }

    return 0;
}