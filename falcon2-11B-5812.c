//Falcon2-11B DATASET v1.0 Category: Networking ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT 8080

int main() {
    struct sockaddr_in server_addr;
    int sockfd, len, opt = 1;

    char buffer[1024];

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
        fprintf(stderr, "Invalid address/mask\n");
        exit(1);
    }

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(1);
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        exit(1);
    }

    while (1) {
        len = recv(sockfd, buffer, sizeof(buffer), 0);

        if (len <= 0) {
            printf("Connection closed\n");
            break;
        }

        printf("%s\n", buffer);

        if (send(sockfd, "Hello from client", strlen("Hello from client"), 0)!= strlen("Hello from client")) {
            perror("send");
            exit(1);
        }
    }

    close(sockfd);
    return 0;
}