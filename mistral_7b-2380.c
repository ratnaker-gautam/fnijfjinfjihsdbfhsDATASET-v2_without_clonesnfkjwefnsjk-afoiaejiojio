//MISTRAL-7B DATASET v1.0 Category: TCP/IP Programming ; Style: systematic
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error_handling(const char *message) {
    perror(message);
    exit(1);
}

int main(int argc, char *argv[]) {
    int serv_sock, cli_sock;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];

    // Creating socket file descriptor
    serv_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (serv_sock == -1) {
        error_handling("Can't open a socket\n");
    }

    // Preparing the sockaddr_in structure
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(PORT);

    // Binding the socket to the address and port
    if (bind(serv_sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        error_handling("Binding failed\n");
    }

    // Listening for incoming connections
    listen(serv_sock, 5);

    printf("Listening on port %d...\n", PORT);

    int client_num = 0;

    while (true) {
        // Accepting an incoming connection
        socklen_t cli_len = sizeof(cli_addr);
        cli_sock = accept(serv_sock, (struct sockaddr *)&cli_addr, &cli_len);
        if (cli_sock == -1) {
            error_handling("Accepting failed\n");
        }
        client_num++;
        printf("Client %d connected: %s:%d\n", client_num,
               inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        // Reading the client's message
        int received_bytes = recv(cli_sock, buffer, BUFFER_SIZE, 0);
        if (received_bytes > 0) {
            printf("Received message from client: %s\n", buffer);
            // Sending an acknowledgement message back to the client
            send(cli_sock, "ACK\n", 3, 0);
        } else {
            printf("Error during message receiving\n");
        }

        // Closing the connection
        close(cli_sock);
    }

    // Closing the listening socket
    close(serv_sock);

    return 0;
}