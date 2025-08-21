//MISTRAL-7B DATASET v1.0 Category: TCP/IP Programming ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void die(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char const *argv[]) {
    int sockfd, newsockfd, client_sockfd;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
        die("socket failed");

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt,
                   sizeof(opt)))
        die("setsockopt");

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&address, sizeof(address)) < 0)
        die("bind failed");

    if (listen(sockfd, 3) < 0)
        die("listen");

    printf("Waiting for incoming connections...\n");

    while (1) {
        if ((client_sockfd = accept(sockfd, (struct sockaddr *)&address,
                                     (socklen_t *)&addrlen))) {
            printf("New connection, IP: %s, Port: %d\n",
                   inet_ntoa(address.sin_addr), ntohs(address.sin_port));

            read(client_sockfd, buffer, BUFFER_SIZE);
            printf("Client Message: %s\n", buffer);

            send(client_sockfd, "Hello from Server!", 13, 0);
            close(client_sockfd);
        }
    }

    return 0;
}