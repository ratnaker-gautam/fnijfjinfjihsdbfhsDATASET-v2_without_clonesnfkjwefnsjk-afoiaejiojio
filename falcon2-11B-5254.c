//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER_IP "127.0.0.1"
#define PORT "80"

int main(int argc, char *argv[]) {
    // Creating a socket
    int sockfd;
    struct sockaddr_in server_addr;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Assigning IP and port number to server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(PORT));
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    // Connecting to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    // Sending data to server
    char buffer[256] = "GET / HTTP/1.1\r\nHost: 127.0.0.1\r\n\r\n";
    send(sockfd, buffer, strlen(buffer), 0);

    // Receiving data from server
    int bytes_recv;
    char response[256];
    bytes_recv = recv(sockfd, response, 255, 0);

    // Closing the socket
    close(sockfd);

    printf("Response from server: %s\n", response);

    return 0;
}