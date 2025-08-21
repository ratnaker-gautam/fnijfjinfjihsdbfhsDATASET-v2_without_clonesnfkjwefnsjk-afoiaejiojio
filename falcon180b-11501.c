//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <netdb.h>

#define BUFFER_SIZE 1024

struct sockaddr_in server_addr;
int sockfd = -1;

void *thread(void *param) {
    char *message = (char *) param;
    send(sockfd, message, strlen(message), 0);
    close(sockfd);
}

int main() {
    char *ip = "localhost";
    int port = 8080;
    char buffer[BUFFER_SIZE];
    int bytes_received;
    char *token;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Failed to create socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr(ip);

    if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        printf("Failed to connect to server\n");
        exit(1);
    }

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, thread, "Hello, World!");
    pthread_join(thread_id, NULL);

    close(sockfd);
    return 0;
}