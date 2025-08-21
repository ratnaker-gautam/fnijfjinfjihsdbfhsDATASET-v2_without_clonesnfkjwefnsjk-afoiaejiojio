//GEMINI-pro DATASET v1.0 Category: Intrusion detection system ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/select.h>
#include <sys/time.h>

int main() {
    // Let's get the network stuff ready!
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];
    int nbytes;

    // Create the server socket.
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set up the server address.
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(4444);

    // Bind the socket to the server address.
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(1);
    }

    // Start listening for connections.
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        exit(1);
    }

    // Now, let's wait for a client to connect.
    client_socket = accept(server_socket, (struct sockaddr*)&client_addr, (socklen_t*)&client_addr);
    if (client_socket < 0) {
        perror("Accept failed");
        exit(1);
    }

    // We've got a connection! Let's chat.
    while ((nbytes = recv(client_socket, buffer, sizeof(buffer), 0)) > 0) {
        // Check for suspicious behavior.
        if (strstr(buffer, "attack") != NULL) {
            // We've got an intruder!
            printf("Intrusion detected! Closing connection.\n");
            close(client_socket);
            break;
        } else {
            // Everything's fine. Echo the message back to the client.
            send(client_socket, buffer, nbytes, 0);
        }
    }

    // Clean up.
    close(server_socket);
    close(client_socket);

    return 0;
}