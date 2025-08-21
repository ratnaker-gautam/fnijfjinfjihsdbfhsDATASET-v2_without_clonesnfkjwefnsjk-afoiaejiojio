//MISTRAL-7B DATASET v1.0 Category: Port Scanner ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define SHocked_FONT "\033[1;31m"
#define NORMAL_FONT "\033[0m"

void die(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int port_is_open(int sockfd, in_port_t port) {
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) != -1) {
        close(sockfd);
        return 0;
    }

    return -1;
}

int main() {
    int sockfd, i;
    char hostname[128];

    if (gethostname(hostname, sizeof(hostname)) != 0) {
        die("gethostname");
    }

    printf("%s%s Port Scanner %s%s v1.0\n", SHocked_FONT, "O_o", NORMAL_FONT, "\n");
    printf("%s%s Compiled on: %s\n", SHocked_FONT, "I_I", __DATE__);
    printf("%s%s Scanning ports on %s:%s\n", SHocked_FONT, "=^=", hostname, NORMAL_FONT);

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        die("socket");
    }

    for (i = 1; i <= 65535; ++i) {
        if (port_is_open(sockfd, i) != -1) {
            printf("%s%d:%s OPEN!%s\n", SHocked_FONT, i, "Port", NORMAL_FONT);
        }
    }

    close(sockfd);
    return EXIT_SUCCESS;
}