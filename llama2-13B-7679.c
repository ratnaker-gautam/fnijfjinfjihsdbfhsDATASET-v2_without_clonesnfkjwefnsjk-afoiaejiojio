//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

struct port_info {
    int port;
    char *name;
};

int main(void) {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];
    struct port_info ports[PORT_RANGE];
    int i, j;

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(1234);

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    // Loop through the range of ports and perform the port scan
    for (i = 0; i < PORT_RANGE; i++) {
        // Create a client socket
        client_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (client_sock < 0) {
            perror("Client socket creation failed");
            continue;
        }

        // Set up the client address
        client_addr.sin_family = AF_INET;
        client_addr.sin_addr.s_addr = INADDR_ANY;
        client_addr.sin_port = htons(i + 1);

        // Connect to the server
        if (connect(client_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("Connection failed");
            close(client_sock);
            continue;
        }

        // Send a SYN packet to the server
        send(client_sock, "SYN", 3, 0);

        // Receive the SYN-ACK packet from the server
        recv(client_sock, buffer, 256, 0);

        // Extract the port number from the SYN-ACK packet
        j = ntohs(*(int *)buffer);

        // Add the port to the list of open ports
        ports[i].port = j;
        ports[i].name = malloc(256);
        sprintf(ports[i].name, "Port %d is open", j);

        // Close the client socket
        close(client_sock);
    }

    // Print the list of open ports
    for (i = 0; i < PORT_RANGE; i++) {
        printf("%s\n", ports[i].name);
    }

    // Close the server socket
    close(sock);

    return 0;
}