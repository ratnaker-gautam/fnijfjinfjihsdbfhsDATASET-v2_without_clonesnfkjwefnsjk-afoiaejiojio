//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_LEN 1024

// Server code to represent the Capulet House.
void start_server() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[MAX_LEN] = {0};
    
    // Creating the socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Capulets: Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Attaching to port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Capulets: Set socket options failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Capulets: Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listening
    if (listen(server_fd, 3) < 0) {
        perror("Capulets: Listen failed");
        exit(EXIT_FAILURE);
    }
    
    printf("Capulet House: Awaiting messages from the Montagues...\n");

    // Accepting connections
    if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
        perror("Capulets: Accept failed");
        exit(EXIT_FAILURE);
    }

    // Communication with clients
    read(new_socket, buffer, MAX_LEN);
    printf("Capulet House received: %s\n", buffer);
    
    // Reply with a message of tragedy
    char *message = "Oh, Romeo! Although we are enemies, my heart longs for a peace that is akin to love.";
    send(new_socket, message, strlen(message), 0);
    
    // Close the socket
    close(new_socket);
    close(server_fd);
}

// Client code to represent Romeo from the Montague House.
void start_client() {
    struct sockaddr_in serv_addr;
    char *hello = "Dear Juliet, why must our families be at odds? My love for you never wanes.";
    char buffer[MAX_LEN] = {0};

    // Creating socket file descriptor
    int sock = 0;
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("Montague: Socket creation error\n");
        return;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convert IPv4 and IPv6 addresses from text to binary
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        printf("Montague: Invalid address or Address not supported\n");
        return;
    }

    // Connecting to server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Montague: Connection Failed\n");
        return;
    }

    // Sending message
    send(sock, hello, strlen(hello), 0);
    printf("Montague spoke: %s\n", hello);
    
    // Receive response
    read(sock, buffer, MAX_LEN);
    printf("Montague heard: %s\n", buffer);
    
    // Close the socket
    close(sock);
}

// Main procedure to run the server and client.
int main(int argc, char const *argv[]) {
    if (fork() == 0) {
        // Child process to start server
        start_server();
    } else {
        // Delay to ensure server starts first
        sleep(1);
        start_client();
    }

    return 0;
}