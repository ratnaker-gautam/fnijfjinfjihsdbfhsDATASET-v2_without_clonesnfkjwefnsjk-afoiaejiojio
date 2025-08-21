//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 // range of ports to allow
#define MAX_CONN 50 // maximum number of connections

int main(int argc, char *argv[]) {
    // create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // set address and port for listening
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(1234); // listen on port 1234
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // listen for incoming connections
    if (listen(sock, MAX_CONN) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // loop to handle incoming connections
    while (1) {
        // accept an incoming connection
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept failed");
            continue;
        }

        // check if the client is requesting a valid port
        char *request = (char *)malloc(1024);
        recv(client_sock, request, 1024, 0);
        if (strcmp(request, "VALID_PORT") != 0) {
            printf("Invalid request. Closing connection...\n");
            close(client_sock);
            continue;
        }

        // check if the client is allowed to connect
        int is_allowed = 0;
        for (int i = 0; i < PORT_RANGE; i++) {
            if (client_addr.sin_port == htons(i)) {
                is_allowed = 1;
                break;
            }
        }

        if (is_allowed == 0) {
            printf("Connection from %s refused. Port %d not allowed.\n",
                   inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
            close(client_sock);
            continue;
        }

        // allow the connection and establish a socket to the client
        int client_sd = socket(AF_INET, SOCK_STREAM, 0);
        if (client_sd < 0) {
            perror("socket creation failed");
            close(client_sock);
            continue;
        }
        connect(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr));
        close(client_sock);

        // handle the client connection
        handle_client(client_sd);

        // close the client socket
        close(client_sd);
    }

    // close the listening socket
    close(sock);

    return 0;
}

void handle_client(int client_sd) {
    // handle the client connection
    char buffer[1024];
    while (1) {
        recv(client_sd, buffer, 1024, 0);
        printf("Received message from client: %s\n", buffer);

        // send a response back to the client
        char *response = "Hello, client!";
        send(client_sd, response, strlen(response), 0);
    }
}