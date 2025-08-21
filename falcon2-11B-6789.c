//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: future-proof
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

#define SERVER_PORT 8080

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <email address>\n", argv[0]);
        return 1;
    }

    struct sockaddr_in server_address;
    int sockfd, portno;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        return 1;
    }

    // Set up the server address
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(SERVER_PORT);
    server_address.sin_addr.s_addr = inet_addr(argv[1]);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Error connecting to server");
        return 1;
    }

    char buffer[1024];
    int n;

    while ((n = recv(sockfd, buffer, sizeof(buffer), 0)) > 0) {
        printf("%s\n", buffer);
        memset(buffer, 0, sizeof(buffer)); // Clear the buffer
    }

    close(sockfd);

    return 0;
}