//Falcon2-11B DATASET v1.0 Category: Smart home light control ; Style: standalone
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <stdlib.h>
#include <fcntl.h>
#include <pthread.h>

#define PORT 8080
#define MAX_BUF_SIZE 1024
#define LED_PATH "/sys/class/leds/led1/trigger"

void* client_thread(void* arg) {
    char buf[MAX_BUF_SIZE];
    struct sockaddr_in server_addr;
    int sockfd, n;
    int led_fd;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("client_thread: socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("client_thread: connect");
        exit(1);
    }

    while (1) {
        printf("Enter a command: ");
        fgets(buf, MAX_BUF_SIZE, stdin);

        n = send(sockfd, buf, strlen(buf), 0);
        if (n < 0) {
            perror("client_thread: send");
            exit(1);
        }

        n = recv(sockfd, buf, MAX_BUF_SIZE, 0);
        if (n < 0) {
            perror("client_thread: recv");
            exit(1);
        }

        printf("Server response: %s\n", buf);
    }

    return NULL;
}

int main() {
    int led_fd;
    pthread_t thread;
    int status;

    led_fd = open(LED_PATH, O_WRONLY);
    if (led_fd < 0) {
        perror("main: open");
        exit(1);
    }

    status = pthread_create(&thread, NULL, client_thread, NULL);
    if (status!= 0) {
        perror("main: pthread_create");
        exit(1);
    }

    pthread_join(thread, NULL);

    close(led_fd);

    return 0;
}