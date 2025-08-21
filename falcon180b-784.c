//Falcon-180B DATASET v1.0 Category: Network Topology Mapper ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX 100
#define PORT 8080

struct sockaddr_in serv_addr;
int opt = 1;
int sockfd[MAX];
int addrlen[MAX];
char buffer[1025];

void *thread(void *arg) {
    int i;
    char *ip_address = (char *) arg;

    for (i = 0; i < MAX; i++) {
        if (sockfd[i] == 0) {
            sockfd[i] = socket(AF_INET, SOCK_STREAM, 0);
            if (sockfd[i] == 0) {
                perror("socket failed");
                exit(EXIT_FAILURE);
            }
            printf("Socket created\n");

            addrlen[i] = sizeof(serv_addr);
            memset(&serv_addr, 0, sizeof(serv_addr));

            serv_addr.sin_family = AF_INET;
            serv_addr.sin_addr.s_addr = inet_addr(ip_address);
            serv_addr.sin_port = htons(PORT);

            if (connect(sockfd[i], (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
                perror("connect failed");
                exit(EXIT_FAILURE);
            }

            printf("Connected to %s\n", inet_ntoa(serv_addr.sin_addr));

            pthread_t thread_id;
            pthread_create(&thread_id, NULL, thread, (void *)ip_address);
        }
    }
}

int main(int argc, char *argv[]) {
    int i;

    if (argc!= 2) {
        printf("Usage:./a.out <IP Address>\n");
        exit(1);
    }

    for (i = 0; i < MAX; i++) {
        sockfd[i] = 0;
    }

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, thread, (void *)argv[1]);

    while (1) {
        sleep(100);
    }

    return 0;
}