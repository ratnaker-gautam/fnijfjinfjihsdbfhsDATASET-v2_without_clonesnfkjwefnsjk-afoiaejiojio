//Code Llama-13B DATASET v1.0 Category: Website Uptime Monitor ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 80
#define MAX_BUFFER 1024

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <hostname>\n", argv[0]);
        return 1;
    }

    int sockfd, n;
    char recvline[MAX_BUFFER];
    struct sockaddr_in server_addr;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        printf("Error: Failed to create socket\n");
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, argv[1], &server_addr.sin_addr) <= 0) {
        printf("Error: Invalid hostname\n");
        return 1;
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error: Failed to connect to server\n");
        return 1;
    }

    while (1) {
        if ((n = read(sockfd, recvline, MAX_BUFFER)) < 0) {
            printf("Error: Failed to read from server\n");
            break;
        }

        if (strstr(recvline, "Uptime")) {
            printf("Server uptime: %s", strchr(recvline, ' ') + 1);
            break;
        }
    }

    close(sockfd);
    return 0;
}