//MISTRAL-7B DATASET v1.0 Category: Port Scanner ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUFFER_SIZE 1024
#define PORT_START 1
#define PORT_END 65535

void banner() {
    printf("\n----------------------------------------------------------\n");
    printf("|                  Port Scanner v1.0                       |\n");
    printf("|                  By: The Inquisitive Coder                 |\n");
    printf("|                                                          |\n");
    printf("|  This tool is designed to scan ports on a given IP address  |\n");
    printf("|  and identify open ports. Use it wisely and responsibly!  |\n");
    printf("----------------------------------------------------------|\n\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <IP_ADDRESS>\n", argv[0]);
        return 1;
    }

    banner();

    const char *ip_address = argv[1];

    int socket_desc, read_size;
    struct sockaddr_in server;
    char buffer[BUFFER_SIZE];

    // Create socket
    socket_desc = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_desc == -1) {
        printf("Couldn't create socket\n");
        return -1;
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(ip_address);
    server.sin_port = htons(PORT_START);

    // Connect to remote server
    if (connect(socket_desc, (struct sockaddr *)&server, sizeof(server)) < 0) {
        printf("Failed to connect to %s on port %d\n", ip_address, PORT_START);
        return -1;
    }

    printf("\nScanning ports from %d to %d on IP address %s...\n", PORT_START, PORT_END, ip_address);

    for (int port = PORT_START; port <= PORT_END; port++) {
        server.sin_port = htons(port);

        if (connect(socket_desc, (struct sockaddr *)&server, sizeof(server)) < 0) {
            continue;
        }

        printf("\nPort %d open!", port);

        // Send "HELLO" message to open port
        send(socket_desc, "HELLO", strlen("HELLO"), 0);
        read_size = recv(socket_desc, buffer, BUFFER_SIZE, 0);

        if (read_size > 0) {
            printf("\nResponse received: %s", buffer);
        }

        close(socket_desc);
    }

    printf("\nScan completed.\n");

    return 0;
}