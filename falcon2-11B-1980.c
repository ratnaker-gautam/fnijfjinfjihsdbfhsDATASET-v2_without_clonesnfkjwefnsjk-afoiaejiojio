//Falcon2-11B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: shape shifting
#include <stdio.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <netdb.h>

#define PORT 8080

int main() {
    int sockfd, valread;
    struct sockaddr_in serveraddr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("ERROR opening socket");
        return 1;
    }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, "127.0.0.1", &serveraddr.sin_addr) <= 0) {
        perror("ERROR converting address");
        return 1;
    }

    if (connect(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        perror("ERROR connecting");
        return 1;
    }

    while (1) {
        printf("Enter a request: ");
        fgets(buffer, sizeof(buffer), stdin);

        valread = send(sockfd, buffer, strlen(buffer), 0);

        if (valread < 0) {
            perror("ERROR sending data");
            return 1;
        }

        valread = recv(sockfd, buffer, sizeof(buffer), 0);

        if (valread < 0) {
            perror("ERROR receiving data");
            return 1;
        }

        printf("Response: %s\n", buffer);
    }

    close(sockfd);
    return 0;
}