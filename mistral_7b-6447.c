//MISTRAL-7B DATASET v1.0 Category: Port Scanner ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <sys/socket.h>

#define IP "192.168.1.1"
#define PORT_MIN 1
#define PORT_MAX 103
#define BUFFER_SIZE 1

int is_open(int port) {
    int sockfd, ret;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    inet_pton(AF_INET, IP, &serv_addr.sin_addr);

    ret = connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr));

    close(sockfd);

    return ret < 0;
}

void print_result(int port) {
    char *status;

    if (is_open(port)) {
        status = "OPEN";
    } else {
        status = "CLOSED";
    }

    printf("Port %d: %s\n", port, status);
}

int main() {
    int i, j;

    for (i = PORT_MIN; i <= PORT_MAX; i++) {
        for (j = 0; j < 13; j++) {
            print_result(i + (j * 10));
            usleep(100000);
        }
    }

    return 0;
}