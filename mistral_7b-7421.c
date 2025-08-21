//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdbool.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define NUM_FILTERS 5
#define FILTER_SIZE 20

typedef struct {
    char filter[FILTER_SIZE][10];
    int threshold;
} Filter;

bool is_spam(const char *message, Filter filters[NUM_FILTERS]) {
    int num_matches = 0;
    for (int i = 0; i < NUM_FILTERS; i++) {
        for (int j = 0; j < strlen(filters[i].filter) && j < strlen(message); j++) {
            if (tolower(message[j]) != tolower(filters[i].filter[j])) {
                break;
            }
            if (j + strlen(filters[i].filter) <= strlen(message) && message[j + strlen(filters[i].filter)] == ' ') {
                num_matches++;
                break;
            }
        }
        if (num_matches >= filters[i].threshold) {
            return true;
        }
        num_matches = 0;
    }
    return false;
}

int main() {
    int sockfd, new_sockfd, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];
    Filter filters[NUM_FILTERS] = {{".edu", 3}, {"viagra", 2}, {"free", 2}, {"money", 2}, {"win", 2}};

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr));

    listen(sockfd, 5);

    printf("Listening on port %d...\n", PORT);

    while (true) {
        clilen = sizeof(cli_addr);
        new_sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        bzero(buffer, BUFFER_SIZE);
        read(new_sockfd, buffer, BUFFER_SIZE);

        if (is_spam(buffer, filters)) {
            write(new_sockfd, "SPAM\n", 5);
            close(new_sockfd);
            continue;
        }

        printf("Message received: %s\n", buffer);

        write(new_sockfd, "OK\n", 3);
        close(new_sockfd);
    }

    close(sockfd);
    return 0;
}