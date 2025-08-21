//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/time.h>

#define PORT 8080

int main() {
    int sockfd, valread, valwrite;
    struct sockaddr_in serv_addr;
    char buffer[256];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        return 1;
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        return 1;
    }

    if (listen(sockfd, 5) < 0) {
        perror("listen failed");
        return 1;
    }

    while (1) {
        if ((valread = accept(sockfd, (struct sockaddr *) NULL, NULL)) < 0) {
            perror("accept failed");
            return 1;
        }

        while ((valwrite = write(valread, "Welcome to TCP/IP Calculator!\n", 33)) < 0) {
            perror("write failed");
            return 1;
        }

        while ((valwrite = read(valread, buffer, 256)) > 0) {
            printf("Client: %s\n", buffer);
            valwrite = write(valread, "Server: ", 7);
            if (strcmp(buffer, "bye") == 0) {
                close(valread);
                break;
            }
            valwrite = write(valread, " = ", 4);
            valwrite = write(valread, buffer, strlen(buffer));
            valwrite = write(valread, "\n", 1);
        }
        close(valread);
    }

    close(sockfd);
    return 0;
}