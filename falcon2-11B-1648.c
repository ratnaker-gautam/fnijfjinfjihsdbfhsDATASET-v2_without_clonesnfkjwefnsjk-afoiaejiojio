//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

#define PORT 25
#define MAX_MESSAGE_LENGTH 1024

int main() {
    int sockfd, n;
    struct sockaddr_in servaddr;
    char buffer[MAX_MESSAGE_LENGTH];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        return 1;
    }

    // Initialize server address structure
    bzero((char *) &servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("connection failed");
        return 1;
    }

    // Send email to the server
    printf("Enter the message: ");
    fgets(buffer, MAX_MESSAGE_LENGTH, stdin);
    buffer[strcspn(buffer, "\n")] = '\0'; // Remove trailing newline

    send(sockfd, buffer, strlen(buffer), 0);

    // Receive email from the server
    n = recv(sockfd, buffer, MAX_MESSAGE_LENGTH, 0);
    if (n < 0) {
        perror("recv failed");
        return 1;
    } else if (n == 0) {
        printf("No email received\n");
    } else {
        printf("Email received: %s\n", buffer);
    }

    // Close the socket
    close(sockfd);

    return 0;
}