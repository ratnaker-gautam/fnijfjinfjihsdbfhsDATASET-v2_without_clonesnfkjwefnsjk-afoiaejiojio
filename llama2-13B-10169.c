//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

struct romantic_port {
    int port;
    char name[50];
};

int main() {
    struct romantic_port ports[PORT_RANGE];
    int sock, client_sock;
    socklen_t client_len = sizeof(struct sockaddr_in);
    char buffer[256];

    // Initialize ports with romantic names
    for (int i = 0; i < PORT_RANGE; i++) {
        ports[i].port = htons(i + 1);
        snprintf(ports[i].name, sizeof(ports[i].name), "My %dth Love", i + 1);
    }

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        return 1;
    }

    // Bind the socket to a specific port
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(1234),
        .sin_addr.s_addr = INADDR_ANY
    };
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        return 1;
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        return 1;
    }

    printf("Listening on port %d...\n", ports[0].port);

    // Accept an incoming connection
    client_sock = accept(sock, (struct sockaddr *)NULL, &client_len);
    if (client_sock < 0) {
        perror("Accept failed");
        return 1;
    }

    // Read data from the client
    recv(client_sock, buffer, 256, 0);
    printf("Received message from client: %s\n", buffer);

    // Send a romantic message back to the client
    char *message = "My heart beats for thee, my love!";
    send(client_sock, message, strlen(message), 0);

    // Close the socket
    close(client_sock);

    return 0;
}