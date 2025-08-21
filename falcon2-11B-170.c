//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BACKLOG 5

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in server_addr, client_addr;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        fprintf(stderr, "Failed to create socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(1);
    }

    if (listen(sockfd, BACKLOG) < 0) {
        perror("Listen failed");
        exit(1);
    }

    while (1) {
        client_addr.sin_family = AF_INET;
        client_addr.sin_port = 0;
        client_addr.sin_addr.s_addr = INADDR_ANY;

        n = sizeof(client_addr);
        if (connect(sockfd, (struct sockaddr *)&client_addr, n) < 0) {
            perror("Connection failed");
            exit(1);
        }

        printf("Connected by client\n");

        char buf[1024];
        while (1) {
            n = read(sockfd, buf, sizeof(buf));
            if (n < 0) {
                perror("Read failed");
                exit(1);
            } else if (n == 0) {
                break;
            }

            printf("%s", buf);
        }

        close(sockfd);
    }

    return 0;
}