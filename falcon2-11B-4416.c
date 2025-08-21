//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sockfd, new_socket, valread;
    struct sockaddr_in server, client;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);
    if (bind(sockfd, (struct sockaddr*)&server, sizeof(server)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        new_socket = accept(sockfd, (struct sockaddr*)&client, (socklen_t*)&valread);
        if (new_socket < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        printf("Connection from %s\n", inet_ntoa(client.sin_addr));

        while ((valread = recv(new_socket, buffer, sizeof(buffer), 0)) > 0) {
            printf("Received %d bytes: %s\n", valread, buffer);
            send(new_socket, buffer, valread, 0);
        }

        close(new_socket);
    }

    close(sockfd);
    return 0;
}