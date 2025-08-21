//GPT-4o-mini DATASET v1.0 Category: TCP/IP Programming ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error_handling(const char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void run_server() {
    int server_fd, client_fd;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE];

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error_handling("socket failed");
    }

    // Attaching socket to the PORT
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        error_handling("setsockopt failed");
    }

    address.sin_family = AF_INET; // IPv4
    address.sin_addr.s_addr = INADDR_ANY; // Any IP address
    address.sin_port = htons(PORT); // Port

    // Binding
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        error_handling("bind failed");
    }

    // Listening
    if (listen(server_fd, 3) < 0) {
        error_handling("listen failed");
    }

    printf("Server is listening on port %d...\n", PORT);

    // Accepting a connection
    if ((client_fd = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen)) < 0) {
        error_handling("accept failed");
    }

    printf("Connection accepted from client.\n");

    // Communicating with client
    int valread;
    while ((valread = read(client_fd, buffer, BUFFER_SIZE)) > 0) {
        buffer[valread] = '\0'; // Null-terminate received string
        printf("Client says: %s", buffer);
        send(client_fd, buffer, valread, 0);
        printf("Echoed: %s", buffer);
    }

    // Closing sockets
    close(client_fd);
    close(server_fd);
}

void run_client(const char *server_ip) {
    int sock = 0;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE] = {0};
    
    // Creating socket file descriptor
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error_handling("Socket creation error");
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, server_ip, &serv_addr.sin_addr) <= 0) {
        error_handling("Invalid address/ Address not supported");
    }

    // Connecting to the server
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error_handling("Connection Failed");
    }

    // Chat loop
    while (1) {
        printf("Enter message to send (\"exit\" to quit): ");
        fgets(buffer, BUFFER_SIZE, stdin);
        
        // Break the loop if user types "exit"
        if (strncmp(buffer, "exit", 4) == 0) {
            break;
        }

        send(sock, buffer, strlen(buffer), 0);
        printf("Message sent: %s", buffer);

        // Wait for echo response
        int valread = read(sock, buffer, BUFFER_SIZE);
        buffer[valread] = '\0'; // Null-terminate received string
        printf("Received echo: %s", buffer);
    }

    // Closing socket
    close(sock);
}

int main(int argc, char const *argv[]) {
    if (argc == 1) {
        // Run as server
        run_server();
    } else if (argc == 2) {
        // Run as client
        run_client(argv[1]);
    } else {
        fprintf(stderr, "Usage: %s [server_ip]\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    return 0;
}