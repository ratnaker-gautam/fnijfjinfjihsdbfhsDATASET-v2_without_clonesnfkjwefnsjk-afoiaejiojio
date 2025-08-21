//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sock1, sock2, sock3, sock4;
    struct sockaddr_in server1, server2, client1, client2;
    socklen_t address_len = sizeof(struct sockaddr_in);
    char buffer[256];

    // Create the first server
    sock1 = socket(AF_INET, SOCK_STREAM, 0);
    memset(&server1, 0, sizeof(server1));
    server1.sin_family = AF_INET;
    server1.sin_addr.s_addr = INADDR_ANY;
    server1.sin_port = htons(PORT);
    bind(sock1, (struct sockaddr *)&server1, address_len);
    listen(sock1, 5);

    // Create the second server
    sock2 = socket(AF_INET, SOCK_STREAM, 0);
    memset(&server2, 0, sizeof(server2));
    server2.sin_family = AF_INET;
    server2.sin_addr.s_addr = INADDR_ANY;
    server2.sin_port = htons(PORT);
    bind(sock2, (struct sockaddr *)&server2, address_len);
    listen(sock2, 5);

    // Create the first client
    sock3 = socket(AF_INET, SOCK_STREAM, 0);
    memset(&client1, 0, sizeof(client1));
    client1.sin_family = AF_INET;
    client1.sin_addr.s_addr = INADDR_ANY;
    client1.sin_port = htons(PORT);
    connect(sock3, (struct sockaddr *)&server1, address_len);

    // Create the second client
    sock4 = socket(AF_INET, SOCK_STREAM, 0);
    memset(&client2, 0, sizeof(client2));
    client2.sin_family = AF_INET;
    client2.sin_addr.s_addr = INADDR_ANY;
    client2.sin_port = htons(PORT);
    connect(sock4, (struct sockaddr *)&server2, address_len);

    // Start the communication loop
    while (1) {
        // Receive message from client1
        recv(sock3, buffer, 256, 0);
        printf("Received message from client1: %s\n", buffer);

        // Send message to client2
        send(sock4, buffer, strlen(buffer), 0);

        // Receive message from client2
        recv(sock4, buffer, 256, 0);
        printf("Received message from client2: %s\n", buffer);

        // Send message to server1
        send(sock3, buffer, strlen(buffer), 0);

        // Receive message from server1
        recv(sock1, buffer, 256, 0);
        printf("Received message from server1: %s\n", buffer);

        // Send message to server2
        send(sock2, buffer, strlen(buffer), 0);

        // Receive message from server2
        recv(sock2, buffer, 256, 0);
        printf("Received message from server2: %s\n", buffer);
    }

    return 0;
}