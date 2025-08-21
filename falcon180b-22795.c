//Falcon-180B DATASET v1.0 Category: Smart home light control ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <curl/curl.h>

#define PORT "8080"
#define LIGHT_ON "ON"
#define LIGHT_OFF "OFF"
#define LIGHT_STATUS "status"

struct sockaddr_in server_addr;
int sockfd;

void *thread(void *ptr) {
    char *message = (char *) ptr;

    while (1) {
        if (send(sockfd, message, strlen(message), 0)!= strlen(message)) {
            printf("Error sending message\n");
            exit(1);
        }
        sleep(1);
    }
}

int main(int argc, char *argv[]) {
    char *ip = "127.0.0.1";
    char http[100];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(PORT));
    server_addr.sin_addr.s_addr = inet_addr(ip);

    if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    char *light_status = "ON";

    while (1) {
        char message[100];
        sprintf(message, "GET /light?status=%s HTTP/1.1", light_status);

        if (send(sockfd, message, strlen(message), 0)!= strlen(message)) {
            printf("Error sending message\n");
            exit(1);
        }

        char response[100];
        if (recv(sockfd, response, sizeof(response), 0) < 0) {
            printf("Error receiving response\n");
            exit(1);
        }

        if (strcmp(response, LIGHT_STATUS) == 0) {
            printf("Light status: %s\n", response);
        } else if (strcmp(response, LIGHT_ON) == 0) {
            printf("Light turned on\n");
        } else if (strcmp(response, LIGHT_OFF) == 0) {
            printf("Light turned off\n");
        }
    }

    close(sockfd);
    return 0;
}