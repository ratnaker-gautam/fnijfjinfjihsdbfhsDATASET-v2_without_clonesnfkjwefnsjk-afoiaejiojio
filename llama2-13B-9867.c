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

int main(void) {
    struct port_info ports[PORT_RANGE];
    int sock, client_sock;
    socklen_t client_len = sizeof(struct sockaddr_in);
    struct sockaddr_in client_addr;
    char buffer[256];

    // Initialize port list
    for (int i = 0; i < PORT_RANGE; i++) {
        ports[i].port = 0;
        ports[i].name[0] = '\0';
    }

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    // Bind socket to any address and port
    client_addr.sin_family = AF_INET;
    client_addr.sin_addr.s_addr = INADDR_ANY;
    client_addr.sin_port = htons(0);
    bind(sock, (struct sockaddr *)&client_addr, sizeof(client_addr));

    // Listen for incoming connections
    listen(sock, 3);

    // Accept incoming connections
    client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
    if (client_sock < 0) {
        perror("Accept failed");
        exit(1);
    }

    // Read data from client
    read(client_sock, buffer, 256);

    // Get port number from client address
    struct sockaddr_in *client_ptr = (struct sockaddr_in *)&client_addr;
    ports[client_ptr->sin_port].port = client_ptr->sin_port;
    strcpy(ports[client_ptr->sin_port].name, inet_ntoa(client_ptr->sin_addr));

    // Print port list
    print_port_list(ports);

    return 0;
}