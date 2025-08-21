//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <arpa/inet.h>

int main()
{
    // Define socket and address structure
    int sockfd;
    struct sockaddr_in serveraddr;

    // Set up the socket and server address
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("ERROR opening socket");
        exit(1);
    }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(21);
    serveraddr.sin_addr.s_addr = inet_addr("192.168.0.1");

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) == -1) {
        perror("ERROR connecting");
        exit(1);
    }

    // Send command to server
    char command[] = "USER anonymous\r\n";
    send(sockfd, command, strlen(command), 0);

    // Receive response from server
    char buffer[256];
    int bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Response from server: %s\n", buffer);

    // Send another command
    command[0] = 'P';
    command[1] = 'A';
    command[2] = '\r';
    command[3] = '\n';
    send(sockfd, command, strlen(command), 0);

    // Receive response from server
    bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Response from server: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}