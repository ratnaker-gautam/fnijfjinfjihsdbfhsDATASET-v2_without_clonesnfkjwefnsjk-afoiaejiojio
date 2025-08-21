//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main() {

    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[100];
    int yes = 1;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Specify the port number to connect to
    portno = 1234;

    // Create address struct for server
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);

    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("ERROR, unable to parse IP address");
        exit(1);
    }

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    // Receive data from server
    n = read(sockfd, buffer, 100);
    if (n < 0) {
        perror("ERROR reading from socket");
        exit(1);
    }

    // Print the received data
    printf("Received data from server: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}