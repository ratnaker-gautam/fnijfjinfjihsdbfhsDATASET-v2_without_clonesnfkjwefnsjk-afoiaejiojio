//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char* argv[]) {
    // Check if the correct number of arguments were given
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <host>\n", argv[0]);
        return 1;
    }

    // Create a socket
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        return 1;
    }

    // Set up the connection parameters
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(0);
    serv_addr.sin_addr.s_addr = inet_addr(argv[1]);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect");
        return 1;
    }

    // Send a ping request
    int count = 0;
    char buf[100];
    while (1) {
        count++;
        sprintf(buf, "Ping %d\r\n", count);
        write(sockfd, buf, strlen(buf));
        if (read(sockfd, buf, 100) < 0) {
            perror("read");
            return 1;
        }
        printf("Reply from %s: bytes=%d time=%d ms\n", argv[1], strlen(buf), atoi(buf));
        if (strcmp(buf, "PONG") == 0) {
            break;
        }
    }

    // Clean up
    close(sockfd);

    return 0;
}