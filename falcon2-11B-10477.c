//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    struct sockaddr_in server;
    int sockfd, port;

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        return 1;
    }

    // Set up server address
    server.sin_family = AF_INET;
    server.sin_port = htons(25);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect failed");
        return 1;
    }

    printf("Connected to server.\n");

    char buffer[1024];
    int n = 0;

    // Send email message
    printf("Enter the email message:\n");
    fgets(buffer, sizeof(buffer), stdin);

    // Send the message
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        perror("write failed");
        return 1;
    }

    printf("Message sent.\n");

    // Close connection
    close(sockfd);

    return 0;
}