//Falcon2-11B DATASET v1.0 Category: Networking ; Style: funny
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#define PORT 8080

int main()
{
    int sockfd, n;
    struct sockaddr_in server_address;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket");
        return 1;
    }

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr*)&server_address, sizeof(server_address)) < 0) {
        printf("Error binding socket");
        return 1;
    }

    if (listen(sockfd, 5) < 0) {
        printf("Error listening on socket");
        return 1;
    }

    while (1) {
        sockfd = accept(sockfd, NULL, NULL);
        if (sockfd < 0) {
            printf("Error accepting connection");
            return 1;
        }

        printf("Got a connection from %s\n", inet_ntoa(server_address.sin_addr));

        char buffer[1024];
        int n = read(sockfd, buffer, sizeof(buffer));
        if (n < 0) {
            printf("Error reading from socket");
            return 1;
        }
        printf("Received %d bytes from client: %s\n", n, buffer);

        char reply[1024] = "You got connected! Have a great day!";
        int m = write(sockfd, reply, strlen(reply));
        if (m < 0) {
            printf("Error writing to socket");
            return 1;
        }
        printf("Sent %d bytes to client: %s\n", m, reply);

        close(sockfd);
    }

    close(sockfd);
    return 0;
}