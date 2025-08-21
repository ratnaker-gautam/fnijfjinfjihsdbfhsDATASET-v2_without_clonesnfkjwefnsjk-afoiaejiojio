//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_BUF_SIZE 1024

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int addrlen;
    char buffer[MAX_BUF_SIZE];

    // Step 1: create a socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        return 1;
    }

    // Step 2: set up a socket address for the server
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Step 3: bind the socket to the address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        return 1;
    }

    // Step 4: start listening for connections
    if (listen(server_socket, 3) < 0) {
        perror("listen failed");
        return 1;
    }

    // Step 5: accept incoming connections
    if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addrlen)) < 0) {
        perror("accept failed");
        return 1;
    }

    while (1) {
        memset(buffer, 0, MAX_BUF_SIZE);
        read(client_socket, buffer, MAX_BUF_SIZE);

        if (strstr(buffer, "GET /admin HTTP/1.1")!= NULL) {
            close(client_socket);
            printf("Blocking access to /admin\n");
        } else {
            write(client_socket, buffer, strlen(buffer));
        }
    }

    return 0;
}