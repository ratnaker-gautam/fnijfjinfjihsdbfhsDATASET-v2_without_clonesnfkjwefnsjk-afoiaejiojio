//Falcon2-11B DATASET v1.0 Category: Building a IMAP Client ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

#define MAX_BUFFER_SIZE 1024

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[MAX_BUFFER_SIZE];
    char response[MAX_BUFFER_SIZE];

    // Initialize socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    // Prepare server address struct
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(993);  // Use standard IMAP port
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");  // Use localhost

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting");
        exit(EXIT_FAILURE);
    }

    printf("Connected to IMAP server.\n");
    printf("Enter IMAP command: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Send IMAP command
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        perror("ERROR writing to socket");
        exit(EXIT_FAILURE);
    }

    // Read server response
    bzero(response, MAX_BUFFER_SIZE);
    n = read(sockfd, response, MAX_BUFFER_SIZE);
    if (n < 0) {
        perror("ERROR reading from socket");
        exit(EXIT_FAILURE);
    }

    // Print server response
    printf("Server response: %s\n", response);

    // Close socket
    close(sockfd);

    return 0;
}