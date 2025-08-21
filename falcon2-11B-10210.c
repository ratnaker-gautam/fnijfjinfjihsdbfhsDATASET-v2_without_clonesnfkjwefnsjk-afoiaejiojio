//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: ephemeral
#include <stdio.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/time.h>

#define PORT 12345

int main() {
    int sockfd, new_fd, addrlen;
    struct sockaddr_in server;
    char buffer[1024];
    char *ip = "127.0.0.1";
    int i;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    memset((char *)&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);

    if (inet_pton(AF_INET, ip, &server.sin_addr) <= 0) {
        fprintf(stderr, "inet_pton() failed\n");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) == -1) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        read(sockfd, buffer, sizeof(buffer));

        if (strncmp(buffer, "Hello", 5) == 0) {
            printf("Received: Hello\n");
        } else if (strncmp(buffer, "World", 5) == 0) {
            printf("Received: World\n");
        } else {
            printf("Received: Unknown message\n");
        }

        send(sockfd, "Hello", 5, 0);
        send(sockfd, "World", 5, 0);
    }

    close(sockfd);
    return 0;
}