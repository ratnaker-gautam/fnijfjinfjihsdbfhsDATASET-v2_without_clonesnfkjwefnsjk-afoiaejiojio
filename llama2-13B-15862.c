//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/select.h>

#define PORT 25
#define BUFFER_SIZE 1024

struct email {
    char *from;
    char *to;
    char *subject;
    char *body;
};

int main() {
    int sock, clients = 0;
    struct email *emails = NULL;
    char buffer[BUFFER_SIZE];

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Bind socket to port
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Email client listening on port %d...\n", PORT);

    while (1) {
        // Accept incoming connection
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        clients++;
        if ((sock = accept(sock, (struct sockaddr *)&client_addr, &client_len)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Read email from client
        printf("Connection established with client...\n");
        while (read(sock, buffer, BUFFER_SIZE) > 0) {
            // Parse email from client
            struct email *email = malloc(sizeof(struct email));
            email->from = strtok(buffer, " ");
            email->to = strtok(NULL, " ");
            email->subject = strtok(NULL, "\n");
            email->body = strtok(NULL, "\n");

            // Add email to list
            emails = realloc(emails, (clients + 1) * sizeof(struct email));
            emails[clients] = *email;
            emails[clients].from = strdup(email->from);
            emails[clients].to = strdup(email->to);
            emails[clients].subject = strdup(email->subject);
            emails[clients].body = strdup(email->body);

            clients++;
        }

        // Send email to all clients
        for (int i = 0; i < clients; i++) {
            send(sock, emails[i].body, strlen(emails[i].body), 0);
        }

        // Clean up
        free(emails);
        clients--;
    }

    return 0;
}