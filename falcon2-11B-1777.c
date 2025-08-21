//Falcon2-11B DATASET v1.0 Category: Port Scanner ; Style: creative
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

#define PORT 80
#define TIMEOUT 3

int main() {
    int sockfd, valread;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("ERROR on binding");
        return 1;
    }

    listen(sockfd, 5);
    printf("Waiting for connection...\n");

    if ((valread = accept(sockfd, (struct sockaddr *)NULL, NULL)) < 0) {
        perror("ERROR on accept");
        return 1;
    }

    printf("Connected!\n");

    char buffer[1024];
    int n;
    while ((n = recv(valread, buffer, sizeof(buffer), 0)) > 0) {
        printf("Received: %s\n", buffer);
        send(valread, "ACK\n", strlen("ACK\n"), 0);
    }

    close(valread);
    close(sockfd);

    return 0;
}