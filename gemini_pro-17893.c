//GEMINI-pro DATASET v1.0 Category: Building a FTP Client ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <signal.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT 21
#define MAX_LINE 4096

int main(int argc, char* argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <ip address> <command>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char* ip_address = argv[1];
    char* command = argv[2];

    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    if (inet_pton(AF_INET, ip_address, &server_addr.sin_addr) != 1) {
        perror("inet_pton");
        return EXIT_FAILURE;
    }

    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect");
        return EXIT_FAILURE;
    }

    char buf[MAX_LINE];
    int n;

    // Send command to server
    snprintf(buf, MAX_LINE, "%s\r\n", command);
    if (send(sockfd, buf, strlen(buf), 0) == -1) {
        perror("send");
        return EXIT_FAILURE;
    }

    // Receive response from server
    while ((n = recv(sockfd, buf, MAX_LINE, 0)) > 0) {
        printf("%s", buf);
        memset(buf, 0, MAX_LINE);
    }

    if (n == -1) {
        perror("recv");
        return EXIT_FAILURE;
    }

    close(sockfd);

    return EXIT_SUCCESS;
}