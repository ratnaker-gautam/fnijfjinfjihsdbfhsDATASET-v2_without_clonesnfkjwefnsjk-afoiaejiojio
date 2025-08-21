//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <time.h>
#include <stdbool.h>

typedef struct {
    char name[32];
    int score;
} user_t;

#define MAX_USERS 1000
user_t users[MAX_USERS];

int main(void) {
    srand(time(NULL));
    int sockfd, new_sockfd, portno, clilen;
    struct sockaddr_in serv_addr, cli_addr;

    portno = 8080;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr));

listen(sockfd, 5);

printf("Puzzling Spam Detector v1.0\n");
printf("Port opened on %d\n", portno);
printf("Waiting for connections...\n");

while (true) {
    clilen = sizeof(cli_addr);
    new_sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);

    if (new_sockfd < 0) {
        perror("Error accepting");
        continue;
    }

    printf("New connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

    char msg[256];
    recv(new_sockfd, msg, 255, 0);

    int len = strlen(msg);
    int i;
    bool spam = false;

    for (i = 0; i < len && users[i].score < 10; i++) {
        if (strstr(msg, users[i].name) != NULL) {
            users[i].score++;
            printf("User %s has spoken: %s\n", users[i].name, msg);
            if (users[i].score >= 10) {
                printf("%s is now a spammer!\n", users[i].name);
                spam = true;
                break;
            }
        }
    }

    if (!spam) {
        for (i = 0; i < MAX_USERS && users[i].score < 1; i++) {
            if (rand() % (len / 2 + 1) == 0) {
                strcpy(users[i].name, msg);
                users[i].score++;
                printf("New user detected: %s\n", users[i].name);
                break;
            }
        }
    }

    send(new_sockfd, "You have been heard.\n", 17, 0);
    close(new_sockfd);
}

return 0;
}