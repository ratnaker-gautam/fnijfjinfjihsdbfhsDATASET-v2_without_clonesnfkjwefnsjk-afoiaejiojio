//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>

#define MAX_MSG_SIZE 64

int main(int argc, char **argv) {
    int server_fd, client_fd, port_no;
    struct sockaddr_in server_addr, client_addr;
    int addr_len = sizeof(server_addr);

    // Create a socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to port 1234
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(1234);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(server_fd, 3);

    while (1) {
        // Accept the incoming connection
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addr_len);
        if (client_fd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Receive the message from the client
        char msg[MAX_MSG_SIZE];
        if (recv(client_fd, msg, MAX_MSG_SIZE - 1, 0) < 0) {
            perror("recv");
            exit(EXIT_FAILURE);
        }
        msg[strcspn(msg, "\n")] = '\0';
        printf("Received message: %s\n", msg);

        // Send an acknowledgement back to the client
        if (send(client_fd, "ACK", 3, 0) < 0) {
            perror("send");
            exit(EXIT_FAILURE);
        }

        // Close the client socket
        close(client_fd);
    }

    close(server_fd);
    return 0;
}