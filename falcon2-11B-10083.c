//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <string.h>
#include <sys/types.h>
#include <sys/time.h>
#include <signal.h>

int main(int argc, char *argv[]) {
    // Creating a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    // Binding the socket
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    int bind_result = bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (bind_result == -1) {
        printf("Error binding socket\n");
        return 1;
    }

    // Listening on the socket
    int listen_result = listen(sockfd, 5);
    if (listen_result == -1) {
        printf("Error listening on socket\n");
        return 1;
    }

    // Accepting connections
    struct sockaddr_in client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_fd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd == -1) {
        printf("Error accepting connection\n");
        return 1;
    }

    // Sending data to the client
    char *data = "Hello, World!";
    int data_size = strlen(data);
    send(client_fd, data, data_size, 0);

    // Closing the socket
    close(sockfd);
    return 0;
}