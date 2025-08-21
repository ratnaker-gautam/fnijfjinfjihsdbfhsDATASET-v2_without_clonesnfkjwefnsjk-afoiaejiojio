//Falcon2-11B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main() {
    int serverfd, newfd, n;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[256];

    if ( (serverfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(1);
    }

    bzero((char *) &servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(1234);

    if (bind(serverfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(serverfd, 3) < 0) {
        perror("listen");
        exit(1);
    }

    while (1) {
        if ((newfd = accept(serverfd, (struct sockaddr *) &cliaddr, (socklen_t *) &n)) < 0) {
            perror("accept");
            exit(1);
        }

        if ((n = read(newfd, buffer, 256)) < 0) {
            perror("read");
            exit(1);
        }

        printf("Received: %s\n", buffer);

        if ((n = write(newfd, "Hello World!", 13)) < 0) {
            perror("write");
            exit(1);
        }

        close(newfd);
    }

    close(serverfd);
    return 0;
}