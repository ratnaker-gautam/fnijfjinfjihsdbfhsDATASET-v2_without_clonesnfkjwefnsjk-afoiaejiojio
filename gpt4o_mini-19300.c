//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int new_sock) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    while ((bytes_read = read(new_sock, buffer, sizeof(buffer)-1)) > 0) {
        buffer[bytes_read] = '\0';  // Null-terminate the string
        printf("Received: %s", buffer);
        // Send the same message back to the client
        write(new_sock, buffer, bytes_read);
    }

    close(new_sock);
    printf("Client disconnected.\n");
}

int main() {
    int sockfd, new_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return EXIT_FAILURE;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(sockfd);
        return EXIT_FAILURE;
    }

    if (listen(sockfd, 5) < 0) {
        perror("Listen failed");
        close(sockfd);
        return EXIT_FAILURE;
    }

    printf("Server listening on port %d...\n", PORT);
    
    while (1) {
        addr_size = sizeof(client_addr);
        new_sock = accept(sockfd, (struct sockaddr*)&client_addr, &addr_size);
        if (new_sock < 0) {
            perror("Accept failed");
            continue;
        }

        printf("Client connected.\n");
        if (fork() == 0) {
            close(sockfd);  // Close the listening socket in the child
            handle_client(new_sock);
            exit(0);
        }
        close(new_sock);  // Close the new socket in the parent
    }

    close(sockfd);
    return EXIT_SUCCESS;
}