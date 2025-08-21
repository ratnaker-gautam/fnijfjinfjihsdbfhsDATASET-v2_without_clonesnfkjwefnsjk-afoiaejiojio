//GEMINI-pro DATASET v1.0 Category: Networking ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Recursive function to send data over a network
int send_data(int sockfd, char *buffer, int len) {
    if (len <= 0) {
        return 0;
    }

    int bytes_sent = send(sockfd, buffer, len, 0);
    if (bytes_sent < 0) {
        perror("send");
        return -1;
    }

    return send_data(sockfd, buffer + bytes_sent, len - bytes_sent);
}

int main() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(9999);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect");
        return EXIT_FAILURE;
    }

    char buffer[1024];
    while (1) {
        printf("Enter a message: ");
        fgets(buffer, sizeof(buffer), stdin);

        int len = strlen(buffer);
        if (len == 0) {
            break;
        }

        if (send_data(sockfd, buffer, len) < 0) {
            break;
        }
    }

    close(sockfd);
    return EXIT_SUCCESS;
}