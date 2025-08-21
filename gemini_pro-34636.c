//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT_MIN 0
#define PORT_MAX 65535

int main(int argc, char *argv[])
{
    int sockfd;
    struct sockaddr_in servaddr;
    socklen_t servaddr_len;
    char buf[1024];
    int port;
    int scanned_ports[PORT_MAX + 1];

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <IP address>\n", argv[0]);
        return EXIT_FAILURE;
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(argv[1]);
    servaddr_len = sizeof(servaddr);

    for (port = PORT_MIN; port <= PORT_MAX; port++) {
        servaddr.sin_port = htons(port);

        if (connect(sockfd, (struct sockaddr *) &servaddr, servaddr_len) == 0) {
            scanned_ports[port] = 1;
            sprintf(buf, "Port %d is open\n", port);
            write(STDOUT_FILENO, buf, strlen(buf));
        } else {
            scanned_ports[port] = 0;
        }
    }

    close(sockfd);

    for (port = PORT_MIN; port <= PORT_MAX; port++) {
        if (scanned_ports[port]) {
            sprintf(buf, "%d\n", port);
            write(STDOUT_FILENO, buf, strlen(buf));
        }
    }

    return EXIT_SUCCESS;
}