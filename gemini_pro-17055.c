//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <pthread.h>
#include <signal.h>

#define PORT 8080

int sockfd;
int is_connected = 0;
pthread_t tid;

void *client_routine(void *arg) {
    char buffer[1024];
    int n;
    while (1) {
        n = read(sockfd, buffer, sizeof(buffer));
        if (n < 0) {
            perror("Error reading from socket");
            exit(1);
        }
        buffer[n] = '\0';
        printf("Received: %s\n", buffer);
        if (strcmp(buffer, "ON") == 0) {
            system("echo 1 > /sys/class/leds/led0/brightness");
        } else if (strcmp(buffer, "OFF") == 0) {
            system("echo 0 > /sys/class/leds/led0/brightness");
        }
    }
    return NULL;
}

void signal_handler(int signum) {
    if (signum == SIGINT) {
        printf("Exiting...\n");
        close(sockfd);
        exit(0);
    }
}

int main() {
    struct sockaddr_in servaddr;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("Error creating socket");
        exit(1);
    }
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    servaddr.sin_port = htons(PORT);
    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("Error connecting to server");
        exit(1);
    }
    is_connected = 1;
    pthread_create(&tid, NULL, client_routine, NULL);
    signal(SIGINT, signal_handler);
    while (1) {
        sleep(1);
    }
    return 0;
}