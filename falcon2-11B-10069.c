//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: Sherlock Holmes
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error in socket creation");
        return 1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(5000);

    bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr));
    if (listen(sockfd, 5) < 0) {
        perror("Error in binding");
        return 1;
    }

    printf("Listening for connections...\n");
    while (1) {
        sockfd = accept(sockfd, NULL, NULL);
        if (sockfd < 0) {
            perror("Error in accept");
            continue;
        }

        printf("Connection accepted from %s:%d\n",
                inet_ntoa(serv_addr.sin_addr),
                ntohs(serv_addr.sin_port));

        bzero(buffer, sizeof(buffer));
        n = read(sockfd, buffer, sizeof(buffer));
        if (n <= 0) {
            perror("Error in reading");
            break;
        }

        printf("Received data: %s\n", buffer);
        write(sockfd, buffer, n);

        close(sockfd);
        break;
    }

    return 0;
}