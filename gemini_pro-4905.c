//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>
#include <sys/ioctl.h>
#include <linux/if.h>

#define PORT 80
#define MAX_CONNECTIONS 10

typedef struct {
    int sockfd;
    struct sockaddr_in addr;
} connection_t;

connection_t connections[MAX_CONNECTIONS];
int num_connections = 0;

void add_connection(int sockfd, struct sockaddr_in addr) {
    if (num_connections == MAX_CONNECTIONS) {
        return;
    }

    connections[num_connections].sockfd = sockfd;
    connections[num_connections].addr = addr;
    num_connections++;
}

void remove_connection(int sockfd) {
    int i;

    for (i = 0; i < num_connections; i++) {
        if (connections[i].sockfd == sockfd) {
            break;
        }
    }

    if (i == num_connections) {
        return;
    }

    connections[i] = connections[num_connections - 1];
    num_connections--;
}

int main(int argc, char **argv) {
    int sockfd, newsockfd, i;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[256];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, MAX_CONNECTIONS);

    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        add_connection(newsockfd, cli_addr);

        if (fork() == 0) {
            close(sockfd);

            while (1) {
                memset(buffer, 0, sizeof(buffer));
                if (read(newsockfd, buffer, sizeof(buffer)) <= 0) {
                    remove_connection(newsockfd);
                    close(newsockfd);
                    exit(0);
                }

                printf("Received: %s", buffer);

                memset(buffer, 0, sizeof(buffer));
                strcpy(buffer, "Hello, world!\n");
                write(newsockfd, buffer, strlen(buffer));
            }
        } else {
            close(newsockfd);
        }
    }

    return 0;
}