//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LEN 1024
#define MAX_SERVER_LEN 2048

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[MAX_SERVER_LEN];

    // Server side
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(1234);

    bind(sock, (struct sockaddr*) &server_addr, sizeof(server_addr));
    listen(sock, 3);

    printf("Server listening on port %d...\n", server_addr.sin_port);

    while (1) {
        client_len = sizeof(client_addr);
        accept(sock, (struct sockaddr*) &client_addr, &client_len);

        // Client side
        printf("Connection established with client IP: %s, port: %d...\n",
               inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Send a random message to the client
        srand(time(NULL));
        char* message = "You have been randomly selected to receive a message!";
        int message_len = strlen(message);
        send(sock, message, message_len, 0);

        // Receive a message from the client
        recv(sock, buffer, MAX_CLIENT_LEN, 0);
        printf("Received message from client: %s\n", buffer);

        // Send an echo message back to the client
        char* echo_message = "Echo message received!";
        int echo_message_len = strlen(echo_message);
        send(sock, echo_message, echo_message_len, 0);

        close(sock);
    }

    return 0;
}