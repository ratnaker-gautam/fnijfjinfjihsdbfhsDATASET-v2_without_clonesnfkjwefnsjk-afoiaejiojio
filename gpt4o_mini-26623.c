//GPT-4o-mini DATASET v1.0 Category: Socket programming ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>       // For close()
#include <arpa/inet.h>   // For sockaddr_in and inet_pton
#include <sys/types.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Function to handle the server's operation
void start_server() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    
    printf("Grateful Echo Server: Listening on port %d...\n", PORT);

    while (1) {
        // Acceptance of a client connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue; // Continue listening even after an error
        }
        
        printf("A delightful client has connected. Address: %s\n", inet_ntoa(address.sin_addr));

        int valread = read(new_socket, buffer, BUFFER_SIZE);
        printf("Grateful Server received: %s\n", buffer);

        // Echoing back the message to client
        send(new_socket, buffer, valread, 0);
        printf("Echoed back the message to the client.\n");

        close(new_socket);
        printf("Disconnected from the client. Grateful for the interaction!\n");
    }
}

void start_client() {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char *hello = "Hello from your grateful client!";
    char buffer[BUFFER_SIZE] = {0};

    // Creating socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("\n Socket creation error \n");
        return;
    }
    
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        printf("\nInvalid address/Address not supported\n");
        return;
    }

    // Connecting to the server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("\nConnection Failed\n");
        return;
    }
    
    send(sock, hello, strlen(hello), 0);
    printf("Grateful Client: Message sent to server: %s\n", hello);

    int valread = read(sock, buffer, BUFFER_SIZE);
    printf("Grateful Client: Received echoed message: %s\n", buffer);

    close(sock);
    printf("Grateful Client: Connection closed. Thankful for the server response!\n");
}

int main() {
    // Start the server in a separate process    
    if (fork() == 0) {
        start_server();
        return 0;
    }

    // Give the server a moment to start
    sleep(1); 

    start_client();

    return 0;
}