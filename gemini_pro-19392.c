//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#define PORT 8080

struct sockaddr_in server_addr, client_addr;
int sockfd, client_sockfd;
char buffer[1024];

void setup_server() {
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    if (listen(sockfd, 5) < 0) {
        perror("Error listening on socket");
        exit(1);
    }

    printf("Server is up and running on port %d\n", PORT);
}

void accept_client() {
    int client_addr_len = sizeof(client_addr);
    client_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_sockfd < 0) {
        perror("Error accepting client");
        exit(1);
    }

    printf("Client connected from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
}

void handle_client() {
    while (1) {
        bzero(buffer, sizeof(buffer));
        int read_bytes = recv(client_sockfd, buffer, sizeof(buffer), 0);
        if (read_bytes < 0) {
            perror("Error reading from client");
            close(client_sockfd);
            break;
        } else if (read_bytes == 0) {
            printf("Client disconnected\n");
            close(client_sockfd);
            break;
        }

        printf("Received from client: %s\n", buffer);
        char response[] = "Hello from the server!";
        int write_bytes = send(client_sockfd, response, strlen(response), 0);
        if (write_bytes < 0) {
            perror("Error writing to client");
            close(client_sockfd);
            break;
        }
    }
}

void cleanup() {
    close(sockfd);
    close(client_sockfd);
}

int main() {
    setup_server();
    while (1) {
        accept_client();
        handle_client();
    }
    cleanup();
    return 0;
}