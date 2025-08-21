//Falcon2-11B DATASET v1.0 Category: Networking ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Function to perform DNS lookup
int lookup(const char *hostname, struct sockaddr_in *result) {
    int sockfd;
    struct sockaddr_in serv_addr;
    socklen_t addrlen = sizeof(serv_addr);

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error creating socket");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error connecting to server");
        exit(1);
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &(int){1}, sizeof(int)) < 0) {
        perror("Error setting socket options");
        exit(1);
    }

    if (send(sockfd, hostname, strlen(hostname), 0) < 0) {
        perror("Error sending hostname");
        exit(1);
    }

    if (recv(sockfd, result, sizeof(struct sockaddr_in), 0) < 0) {
        perror("Error receiving address");
        exit(1);
    }

    return 0;
}

int main() {
    char hostname[256];

    while (1) {
        printf("Enter hostname: ");
        fgets(hostname, sizeof(hostname), stdin);

        if (hostname[0] == 'q' || hostname[0] == 'Q')
            break;

        struct sockaddr_in result;
        int status = lookup(hostname, &result);

        if (status == 0) {
            printf("IP address: %s\n", inet_ntoa(result.sin_addr));
        } else {
            perror("Error performing DNS lookup");
        }
    }

    return 0;
}