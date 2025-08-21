//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

#define TRUE    1
#define FALSE   0
#define PORT    8080
#define BACKLOG 5

int main(int argc, char *argv[]) {
    int sd, newsd;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t clilen;
    char buffer[1024];

    if ((sd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(1);
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    if (bind(sd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    listen(sd, BACKLOG);

    while (TRUE) {
        if ((newsd = accept(sd, (struct sockaddr *)&cliaddr, &clilen)) < 0) {
            perror("accept failed");
            exit(1);
        }

        printf("Connection from: %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        while (TRUE) {
            memset(buffer, 0, sizeof(buffer));
            if (recv(newsd, buffer, sizeof(buffer), 0) <= 0) {
                break;
            }

            printf("Received message: %s\n", buffer);

            if (send(newsd, buffer, strlen(buffer), 0) <= 0) {
                break;
            }
        }

        close(newsd);
    }

    close(sd);

    return 0;
}