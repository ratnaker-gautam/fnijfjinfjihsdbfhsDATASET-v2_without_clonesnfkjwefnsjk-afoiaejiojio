//Falcon2-11B DATASET v1.0 Category: Wireless Network Scanner ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <stdlib.h>

#define MAX_BUF_SIZE 512

int main(int argc, char *argv[])
{
    int sockfd, valread, valwrite, newsockfd, portno, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX_BUF_SIZE];

    if (argc!= 2) {
        printf("Usage: %s <IP Address>\n", argv[0]);
        return 1;
    }

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("ERROR opening socket");
        return 1;
    }

    // Resolve the server address and port
    if (inet_pton(AF_INET, argv[1], &serv_addr.sin_addr) <= 0) {
        fprintf(stderr, "ERROR, could not resolve address\n");
        return 1;
    }
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(0);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        return 1;
    }

    // Send the data
    printf("Enter the data to be sent: ");
    fgets(buffer, MAX_BUF_SIZE, stdin);
    valwrite = send(sockfd, buffer, strlen(buffer), 0);
    if (valwrite < 0) {
        perror("ERROR sending data");
        return 1;
    }

    // Receive the data
    valread = recv(sockfd, buffer, MAX_BUF_SIZE, 0);
    if (valread < 0) {
        perror("ERROR receiving data");
        return 1;
    }
    printf("Received: %s\n", buffer);

    // Close the socket
    close(sockfd);

    return 0;
}