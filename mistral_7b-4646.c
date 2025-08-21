//MISTRAL-7B DATASET v1.0 Category: Port Scanner ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT_MIN 1
#define PORT_MAX 65535
#define BUFFER_SIZE 1024
#define TIMEOUT 500

void banner() {
    printf("\n");
    printf("__________________________________________________\n");
    printf("|           Port Scanner v1.0              | \n");
    printf("|________________________________________| \n");
    printf("|                                      |\n");
    printf("|  Scanning Ports from %d to %d           |\n", PORT_MIN, PORT_MAX);
    printf("|                                      |\n");
    printf("|________________________________________| \n");
}

int check_port(int port) {
    int sockfd, ret;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    ret = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (ret < 0) {
        perror("connect");
        close(sockfd);
        return 0;
    }

    close(sockfd);
    return 1;
}

int main(int argc, char *argv[]) {
    banner();

    int i, port;

    for (i = PORT_MIN; i <= PORT_MAX; i++) {
        port = i;

        if (check_port(port)) {
            printf("\nPort %d is open.\n", port);
        }

        usleep(TIMEOUT * 1000);
    }

    printf("\nScan completed.\n");

    return EXIT_SUCCESS;
}