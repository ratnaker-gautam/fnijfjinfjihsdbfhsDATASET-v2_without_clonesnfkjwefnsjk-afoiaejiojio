//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080

int main() {
    int sockfd, n;
    struct sockaddr_in server_addr;
    char buffer[1024];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        if ((n = accept(sockfd, NULL, NULL)) < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        printf("Connection accepted from %s\n", inet_ntoa(server_addr.sin_addr));

        if (recv(n, buffer, sizeof(buffer), 0) < 0) {
            perror("ERROR receiving data");
            exit(1);
        }

        printf("Received data: %s\n", buffer);

        send(n, buffer, sizeof(buffer), 0);

        close(n);
    }

    return 0;
}