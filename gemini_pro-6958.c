//GEMINI-pro DATASET v1.0 Category: Drone Remote Control ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <inttypes.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 49500
#define BUFFER_SIZE 1024

int main() {
    int sockfd;
    struct sockaddr_in servaddr;
    char buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);

    while (true) {
        printf("Enter command: ");
        fgets(buffer, BUFFER_SIZE, stdin);

        if (strcmp(buffer, "quit\n") == 0) {
            break;
        }

        if (sendto(sockfd, buffer, strlen(buffer), 0, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
            perror("sendto");
            return EXIT_FAILURE;
        }

        if (recvfrom(sockfd, buffer, BUFFER_SIZE, 0, NULL, NULL) < 0) {
            perror("recvfrom");
            return EXIT_FAILURE;
        }

        printf("Received response: %s", buffer);
    }

    close(sockfd);

    return EXIT_SUCCESS;
}