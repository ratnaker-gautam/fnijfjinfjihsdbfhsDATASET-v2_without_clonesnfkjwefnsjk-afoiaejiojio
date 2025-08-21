//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: systematic
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[256];

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        return 1;
    }

    // Specify the port number
    portno = 12345;

    // Convert the port number to network byte order
    serv_addr.sin_port = htons(portno);

    // Specify the address of the server (0.0.0.0 means all available interfaces)
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        return 1;
    }

    printf("Enter your message:\n");
    fgets(buffer, 256, stdin);

    // Send the message
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        perror("write failed");
        return 1;
    }

    // Receive the response
    bzero(buffer, 256);
    n = read(sockfd, buffer, 256);
    if (n < 0) {
        perror("read failed");
        return 1;
    }

    printf("Server response: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}