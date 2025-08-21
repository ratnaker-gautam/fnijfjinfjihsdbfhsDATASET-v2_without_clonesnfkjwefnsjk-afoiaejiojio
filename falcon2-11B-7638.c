//Falcon2-11B DATASET v1.0 Category: Expense Tracker ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <string.h>

#define PORT 8080
#define MAXLINE 1024

typedef struct {
    char name[MAXLINE];
    int amount;
} Expense;

int main() {
    int sockfd, portno, n;
    struct sockaddr_in servaddr;
    char buffer[MAXLINE];

    Expense expenses[10];

    for (int i = 0; i < 10; i++) {
        expenses[i].name[0] = '\0';
        expenses[i].amount = 0;
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    while (1) {
        printf("Waiting for connection...\n");
        portno = htons(PORT);
        bzero(buffer, MAXLINE);
        n = read(sockfd, buffer, MAXLINE);
        if (n < 0) {
            perror("read failed");
            exit(EXIT_FAILURE);
        }

        if (buffer[0] == 'A') {
            printf("Adding expense: %s\n", buffer);
            expenses[0].name[0] = '\0';
            expenses[0].amount = atoi(buffer + 1);
            printf("Expense added!\n");
        } else if (buffer[0] == 'D') {
            printf("Deleting expense: %s\n", buffer);
            for (int i = 0; i < 10; i++) {
                if (strcmp(buffer, expenses[i].name) == 0) {
                    printf("Expense deleted!\n");
                    for (int j = i; j < 10; j++) {
                        expenses[j] = expenses[j + 1];
                    }
                    break;
                }
            }
        } else if (buffer[0] == 'L') {
            printf("Listing expenses:\n");
            for (int i = 0; i < 10; i++) {
                printf("%s: %d\n", expenses[i].name, expenses[i].amount);
            }
        } else {
            printf("Invalid command\n");
        }

        printf("Waiting for connection...\n");
        portno = htons(PORT);
        bzero(buffer, MAXLINE);
        n = read(sockfd, buffer, MAXLINE);
        if (n < 0) {
            perror("read failed");
            exit(EXIT_FAILURE);
        }
    }

    close(sockfd);
    return 0;
}