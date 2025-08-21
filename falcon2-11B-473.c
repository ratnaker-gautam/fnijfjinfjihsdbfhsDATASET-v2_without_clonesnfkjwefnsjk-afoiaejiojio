//Falcon2-11B DATASET v1.0 Category: Wireless Network Scanner ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <netinet/in.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sockfd, n, i, len, portno, addrlen;
    struct sockaddr_in serv_addr;
    struct hostent *server;
    char *router_name;
    char buffer[1024];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Set up the address struct
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(80);
    serv_addr.sin_addr.s_addr = inet_addr("192.168.1.1"); // Default gateway IP address
    addrlen = sizeof(serv_addr);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, addrlen) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    // Send HTTP request to the server
    n = sprintf(buffer, "GET / HTTP/1.1\r\nHost: %s\r\n\r\n", "localhost");
    send(sockfd, buffer, n, 0);

    // Receive server response
    len = recv(sockfd, buffer, 1024, 0);
    if (len < 0) {
        perror("ERROR receiving data");
        exit(1);
    }
    printf("Server response: %s\n", buffer);

    // Close socket
    close(sockfd);

    return 0;
}