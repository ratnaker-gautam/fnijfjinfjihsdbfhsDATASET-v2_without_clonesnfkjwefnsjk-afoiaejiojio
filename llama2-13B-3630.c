//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LEN 1024
#define MAX_SERVER_LEN 2048

struct client_info {
    char name[MAX_CLIENT_LEN];
    char address[INET_ADDRSTRLEN];
};

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };
    int client_sock = socket(AF_INET, SOCK_STREAM, 0);
    struct client_info client_info;

    // Create server socket
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }
    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    // Accept client connection
    socklen_t client_len = sizeof(client_info);
    client_sock = accept(sock, (struct sockaddr *)&client_info.address, &client_len);
    if (client_sock < 0) {
        perror("accept failed");
        exit(1);
    }

    // Read client message
    char message[1024];
    read(client_sock, message, 1024);

    // Process client message
    if (strcmp(message, "Hello, Server!") == 0) {
        // Send response
        char *response = "Hello, Client!";
        send(client_sock, response, strlen(response), 0);
    } else {
        // Handle invalid message
        char *error_message = "Invalid message";
        send(client_sock, error_message, strlen(error_message), 0);
    }

    // Close client socket
    close(client_sock);

    // Wait for next client connection
    printf("Waiting for next client...\n");
    sleep(1);

    return 0;
}