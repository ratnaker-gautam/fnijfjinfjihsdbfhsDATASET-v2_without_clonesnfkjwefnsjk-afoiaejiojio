//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>

#define PORT 8080

int main() {
    int sfd, cfd, len;
    struct sockaddr_in saddr, caddr;

    sfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(PORT);
    saddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sfd, (struct sockaddr *)&saddr, sizeof(saddr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(sfd, 10) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    len = sizeof(caddr);

    while (1) {
        cfd = accept(sfd, (struct sockaddr *)&caddr, &len);
        if (cfd == -1) {
            perror("accept");
            continue;
        }

        char *message = "Thank you for connecting!\n";

        if (send(cfd, message, strlen(message), 0) == -1) {
            perror("send");
            close(cfd);
            continue;
        }

        close(cfd);
    }

    close(sfd);

    return EXIT_SUCCESS;
}