//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#define PORT 8080

int main() {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    int opt = 1;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    memset(&serv_addr, '0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("inet_pton");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    while (1) {
        n = read(sockfd, buffer, sizeof(buffer));
        if (n <= 0) {
            perror("read");
            exit(EXIT_FAILURE);
        }
        printf("%s\n", buffer);
        n = write(sockfd, "Hello World\n", sizeof("Hello World\n"));
        if (n < 0) {
            perror("write");
            exit(EXIT_FAILURE);
        }
    }

    return 0;
}