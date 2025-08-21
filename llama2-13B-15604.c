//LLAMA2-13B DATASET v1.0 Category: Socket programming ; Style: distributed
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock1, sock2;
    struct sockaddr_in server1, server2;
    socklen_t client_len = sizeof(struct sockaddr_in);
    char buffer[BUFFER_SIZE];

    // Create sockets
    sock1 = socket(AF_INET, SOCK_STREAM, 0);
    sock2 = socket(AF_INET, SOCK_STREAM, 0);

    // Set server addresses
    server1.sin_family = AF_INET;
    server1.sin_addr.s_addr = INADDR_ANY;
    server1.sin_port = htons(PORT);

    server2.sin_family = AF_INET;
    server2.sin_addr.s_addr = INADDR_ANY;
    server2.sin_port = htons(PORT);

    // Bind sockets to addresses
    bind(sock1, (struct sockaddr *)&server1, sizeof(server1));
    bind(sock2, (struct sockaddr *)&server2, sizeof(server2));

    // Listen for incoming connections
    listen(sock1, 3);
    listen(sock2, 3);

    // Accept connections
    int client_fd = accept(sock1, (struct sockaddr *)&client_len, NULL);
    int server_fd = accept(sock2, (struct sockaddr *)&client_len, NULL);

    // Communicate
    while (1) {
        recv(client_fd, buffer, BUFFER_SIZE, 0);
        printf("Client message: %s\n", buffer);
        send(server_fd, "Hello, server!", 13, 0);
    }

    return 0;
}