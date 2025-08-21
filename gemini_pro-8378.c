//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    // Create a socket, and if it fails, let's skip the rest of the party.
    int welcome_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (welcome_socket < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Now, let's give our socket an address and a port. We'll use the magical IP address 0.0.0.0 and port 8080.
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(8080);

    // Bind our socket to the address. If it fails, let's not be sad, but instead tell our friends (the users) about the troubles.
    if (bind(welcome_socket, (struct sockaddr *) &server_address, sizeof(server_address)) < 0) {
        perror("bind");
        return EXIT_FAILURE;
    }

    // Time to listen to incoming connections. We'll set the queue size to 5, so that we can handle multiple connections gracefully.
    if (listen(welcome_socket, 5) < 0) {
        perror("listen");
        return EXIT_FAILURE;
    }

    // Now let's wait for a client to connect. We'll use the accept function, which will block until a client connects.
    int connection_socket;
    connection_socket = accept(welcome_socket, NULL, NULL);
    if (connection_socket < 0) {
        perror("accept");
        return EXIT_FAILURE;
    }

    // A client has connected! Let's send them a cheerful greeting.
    const char *greeting = "Hello, world!\n";
    if (send(connection_socket, greeting, strlen(greeting), 0) < 0) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Now, let's receive a message from the client. We'll use the recv function, and specify a buffer size of 1024 bytes.
    char buffer[1024];
    int received_bytes = recv(connection_socket, buffer, sizeof(buffer), 0);
    if (received_bytes < 0) {
        perror("recv");
        return EXIT_FAILURE;
    }

    // Print the message we received from the client.
    printf("Client says: %s\n", buffer);

    // Close the connection socket.
    close(connection_socket);
    
    // Close the welcome socket.
    close(welcome_socket);
    
    return EXIT_SUCCESS;
}