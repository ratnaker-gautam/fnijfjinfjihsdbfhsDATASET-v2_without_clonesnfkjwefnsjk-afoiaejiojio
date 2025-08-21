//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/types.h>

#define TRUE   1
#define FALSE  0
#define PORT 8888
#define BACKLOG 10
#define MAX_LINE 1024

int main(int argc, char *argv[]) {
    int sd, newsd;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[MAX_LINE];
    int n;
    int count = 0;

    if (argc!= 2) {
        printf("Usage: %s <IP Address>\n", argv[0]);
        exit(1);
    }

    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd < 0) {
        printf("socket failed\n");
        exit(1);
    }

    bzero(&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr(argv[1]);
    servaddr.sin_port = htons(PORT);

    if (bind(sd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        printf("bind failed\n");
        exit(1);
    }

    if (listen(sd, BACKLOG) < 0) {
        printf("listen failed\n");
        exit(1);
    }

    while (TRUE) {
        printf("Waiting for client connection...\n");
        newsd = accept(sd, (struct sockaddr *)&cliaddr, sizeof(cliaddr));
        if (newsd < 0) {
            printf("accept failed\n");
            exit(1);
        }

        printf("Client connected with IP: %s and Port: %d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

        while (TRUE) {
            bzero(buffer, MAX_LINE);
            n = read(newsd, buffer, MAX_LINE);
            if (n <= 0) {
                printf("Client disconnected\n");
                break;
            }

            buffer[n] = '\0';
            printf("Received message: %s\n", buffer);

            if (count == 0) {
                send(newsd, "Welcome to the server!", strlen("Welcome to the server!"), 0);
            }

            if (strncmp(buffer, "bye", 3) == 0) {
                send(newsd, "Goodbye! Have a nice day!", strlen("Goodbye! Have a nice day!"), 0);
                break;
            }

            count++;
        }

        close(newsd);
    }

    close(sd);
    return 0;
}