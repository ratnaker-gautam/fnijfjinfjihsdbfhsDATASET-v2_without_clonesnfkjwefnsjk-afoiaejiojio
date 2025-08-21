//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024

struct port_info {
    int port;
    char name[64];
};

void print_port_list(struct port_info *ports) {
    int i;
    for (i = 0; i < PORT_RANGE; i++) {
        if (ports[i].port != 0) {
            printf("%d - %s\n", ports[i].port, ports[i].name);
        }
    }
}

int main(int argc, char *argv[]) {
    struct port_info ports[PORT_RANGE];
    int sock, client_sock;
    socklen_t client_len = sizeof(struct sockaddr_in);
    struct sockaddr_in server_addr, client_addr;
    char buffer[256];

    // Initialize port list
    memset(ports, 0, sizeof(ports));

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind socket to address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("Listening failed");
        exit(1);
    }

    // Accept incoming connection
    client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
        perror("Accept failed");
        exit(1);
    }

    // Read data from client
    read(client_sock, buffer, 256);
    printf("Client message: %s\n", buffer);

    // Send response to client
    char *message = "Hello, client!";
    send(client_sock, message, strlen(message), 0);

    // Close sockets
    close(sock);
    close(client_sock);

    // Print port list
    print_port_list(ports);

    return 0;
}