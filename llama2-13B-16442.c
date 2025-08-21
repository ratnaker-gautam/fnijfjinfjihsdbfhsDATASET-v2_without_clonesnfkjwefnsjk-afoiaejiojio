//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan
#define MAX_CONNECTIONS 50  // maximum number of connections to open

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[256];
    int port, found = 0;

    // create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // set address and port of server
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(1234);

    // bind socket to address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // listen for incoming connections
    if (listen(sock, MAX_CONNECTIONS) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // loop to scan all ports in range
    for (port = 1; port < PORT_RANGE; port++) {
        // create client socket
        client_sock = socket(AF_INET, SOCK_STREAM, 0);
        if (client_sock < 0) {
            perror("client socket creation failed");
            continue;
        }

        // set address and port of client
        client_addr.sin_family = AF_INET;
        client_addr.sin_addr.s_addr = INADDR_ANY;
        client_addr.sin_port = htons(port);

        // connect client to server
        if (connect(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
            perror("connect failed");
            close(client_sock);
            continue;
        }

        // send greeting message to client
        send(client_sock, "Hello, client!", 13, 0);

        // receive response from client
        recv(client_sock, buffer, 256, 0);

        // check if client responded with "Hello, server!"
        if (strstr(buffer, "Hello, server!") != NULL) {
            found++;
            printf("Port %d is open and responding\n", port);
        }

        // close client socket and move on to next port
        close(client_sock);
    }

    // print final result
    printf("Port scan completed with %d open ports\n", found);

    // close server socket
    close(sock);

    return 0;
}