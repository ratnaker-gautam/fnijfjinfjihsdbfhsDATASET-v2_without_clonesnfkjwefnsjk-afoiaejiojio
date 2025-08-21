//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, opt = 1;
    struct sockaddr_in serv_addr, cli_addr;
    int addrlen = sizeof(cli_addr);

    char buffer[1024] = {0};
    char *hello = "Hello from server\n";

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(1);
    }

    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    if (listen(sockfd, 3) < 0) {
        perror("listen");
        exit(1);
    }

    while (1) {
        if ((newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &addrlen)) < 0) {
            perror("accept");
            exit(1);
        }

        if (read(newsockfd, buffer, sizeof(buffer)) < 0) {
            perror("read");
            exit(1);
        }

        printf("%s\n", buffer);

        if (strcmp(buffer, "on") == 0) {
            // Turn on light
        } else if (strcmp(buffer, "off") == 0) {
            // Turn off light
        } else {
            // Send error message
        }

        if (write(newsockfd, hello, strlen(hello)) < 0) {
            perror("write");
            exit(1);
        }

        close(newsockfd);
    }

    return 0;
}