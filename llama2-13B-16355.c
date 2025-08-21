//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 10
#define MAX_PACKET_SIZE 1024

struct client_info {
    int sock;
    char ip_address[INET_ADDRSTRLEN];
    char client_name[256];
};

int main(int argc, char *argv[]) {
    int listen_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[MAX_PACKET_SIZE];
    struct client_info client_list[MAX_CLIENT_CONNECTIONS];
    int i;

    // Create the listening socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd < 0) {
        perror("Error creating listening socket");
        exit(EXIT_FAILURE);
    }

    // Set up the listening address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the listening socket to the address and port
    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding listening socket");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(listen_fd, 3) < 0) {
        perror("Error listening for incoming connections");
        exit(EXIT_FAILURE);
    }

    printf("Listening for incoming connections...\n");

    // Loop indefinitely to handle incoming connections
    while (1) {
        // Accept an incoming connection
        client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("Error accepting incoming connection");
            exit(EXIT_FAILURE);
        }

        // Get the client's IP address and name
        inet_ntop(AF_INET, &client_addr.sin_addr, client_list[0].ip_address, INET_ADDRSTRLEN);
        strncpy(client_list[0].client_name, "Unknown", 256);

        // Handle the incoming connection
        handle_client(client_fd, client_list);

        // Close the client socket
        close(client_fd);
    }

    return 0;
}

void handle_client(int client_fd, struct client_info *client_list) {
    char buffer[MAX_PACKET_SIZE];
    int bytes_read, bytes_written;

    // Read data from the client
    bytes_read = read(client_fd, buffer, MAX_PACKET_SIZE);
    if (bytes_read < 0) {
        perror("Error reading from client");
        exit(EXIT_FAILURE);
    }

    // Print the client's message
    printf("Received message from client: %s\n", buffer);

    // Send a response back to the client
    strcpy(buffer, "Hello, client!");
    bytes_written = write(client_fd, buffer, strlen(buffer));
    if (bytes_written < 0) {
        perror("Error writing to client");
        exit(EXIT_FAILURE);
    }

    // Update the client's information
    strncpy(client_list[0].client_name, "Happy Client", 256);

    // Close the client socket
    close(client_fd);
}