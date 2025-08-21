//GEMINI-pro DATASET v1.0 Category: Phone Book ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_CONNECTIONS 100
#define MAX_NAME_SIZE 100
#define MAX_NUMBER_SIZE 100

typedef struct {
    char name[MAX_NAME_SIZE];
    char number[MAX_NUMBER_SIZE];
} phone_entry;

typedef struct {
    int fd;
    phone_entry entry;
} connection;

int main() {
    int sockfd, newsockfd, i;
    struct sockaddr_in serv_addr, cli_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, MAX_CONNECTIONS);

    connection connections[MAX_CONNECTIONS];
    int num_connections = 0;

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) sizeof(cli_addr));
        if (newsockfd < 0) {
            perror("ERROR on accept");
        }

        connections[num_connections].fd = newsockfd;
        read(newsockfd, &connections[num_connections].entry, sizeof(phone_entry));
        num_connections++;

        for (i = 0; i < num_connections; i++) {
            if (strcmp(connections[i].entry.name, connections[num_connections].entry.name) == 0) {
                write(connections[num_connections].fd, connections[i].entry.number, strlen(connections[i].entry.number));
                close(connections[num_connections].fd);
                break;
            }
        }

        if (i == num_connections) {
            write(connections[num_connections].fd, "Not found", strlen("Not found"));
            close(connections[num_connections].fd);
        }
    }

    close(sockfd);

    return 0;
}