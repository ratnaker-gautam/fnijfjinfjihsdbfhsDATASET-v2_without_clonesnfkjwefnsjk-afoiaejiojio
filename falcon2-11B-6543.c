//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>

int main() {
    struct sockaddr_in server_address;
    struct sockaddr_in client_address;
    int sockfd, newsockfd, portno, pid, client_len;
    char buffer[1024];

    pid = fork();
    if (pid == 0) {
        // Child process
        printf("Child process started\n");
        bzero(&server_address, sizeof(server_address));
        server_address.sin_family = AF_INET;
        server_address.sin_port = htons(8888);
        server_address.sin_addr.s_addr = inet_addr("127.0.0.1");

        if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
            perror("ERROR opening socket");
            exit(1);
        }

        if (bind(sockfd, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
            perror("ERROR on binding");
            exit(1);
        }

        if (listen(sockfd, 5) == -1) {
            perror("ERROR on listen");
            exit(1);
        }

        if ((newsockfd = accept(sockfd, (struct sockaddr *) &client_address, (socklen_t *) &client_len)) == -1) {
            perror("ERROR on accept");
            exit(1);
        }

        printf("Connection from %s\n", inet_ntoa(client_address.sin_addr));
        while (1) {
            bzero(buffer, sizeof(buffer));
            if (read(newsockfd, buffer, sizeof(buffer)) <= 0) {
                break;
            }
            printf("Received: %s\n", buffer);
            if (strncmp(buffer, "DROP", 4) == 0) {
                close(newsockfd);
                exit(0);
            }
            if (strncmp(buffer, "ALLOW", 4) == 0) {
                send(newsockfd, "ALLOW\n", 6, 0);
                close(newsockfd);
                exit(0);
            }
            if (strncmp(buffer, "DENY", 4) == 0) {
                send(newsockfd, "DENY\n", 5, 0);
                close(newsockfd);
                exit(0);
            }
        }
    } else {
        // Parent process
        printf("Parent process started\n");
        bzero(&server_address, sizeof(server_address));
        server_address.sin_family = AF_INET;
        server_address.sin_port = htons(8888);
        server_address.sin_addr.s_addr = inet_addr("127.0.0.1");

        if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
            perror("ERROR opening socket");
            exit(1);
        }

        if (connect(sockfd, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
            perror("ERROR on connect");
            exit(1);
        }

        printf("Connected to server\n");
        while (1) {
            bzero(buffer, sizeof(buffer));
            if (read(sockfd, buffer, sizeof(buffer)) <= 0) {
                break;
            }
            printf("Received: %s\n", buffer);
            if (strncmp(buffer, "DROP", 4) == 0) {
                close(sockfd);
                exit(0);
            }
            if (strncmp(buffer, "ALLOW", 4) == 0) {
                send(sockfd, "ALLOW\n", 6, 0);
                close(sockfd);
                exit(0);
            }
            if (strncmp(buffer, "DENY", 4) == 0) {
                send(sockfd, "DENY\n", 5, 0);
                close(sockfd);
                exit(0);
            }
        }
    }
    return 0;
}