//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>
#include <pthread.h>

#define MAX 100
#define PORT 8080

int sockfd, newsockfd;
struct sockaddr_in serv_addr, cli_addr;
int opt = 1;
char buffer[MAX];

void *thread1(void *arg) {

    while(1) {
        if(strcmp(buffer, "hello") == 0) {
            send(newsockfd, "world", strlen("world"), 0);
        }
    }
}

int main() {

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));
    listen(sockfd, 5);

    while(1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));
        printf("Connection from %s on port %d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        pthread_t thread_id;
        pthread_create(&thread_id, NULL, thread1, (void *)&newsockfd);
        pthread_detach(thread_id);
    }

    close(sockfd);
    return 0;
}