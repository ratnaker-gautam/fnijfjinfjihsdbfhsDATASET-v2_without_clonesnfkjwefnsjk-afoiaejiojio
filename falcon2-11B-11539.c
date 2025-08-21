//Falcon2-11B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080

typedef struct {
    int x;
    int y;
} Point;

void* move_rc_vehicle(void* args) {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    Point *point;

    point = (Point*)args;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr) <= 0) {
        perror("Invalid address/address not supported");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error connecting");
        exit(1);
    }

    while (1) {
        n = read(sockfd, &point->x, sizeof(int));
        if (n < 0) {
            perror("Error reading from socket");
            exit(1);
        }
        printf("Moving RC vehicle to x: %d\n", point->x);

        n = write(sockfd, &point->y, sizeof(int));
        if (n < 0) {
            perror("Error writing to socket");
            exit(1);
        }
        printf("Moving RC vehicle to y: %d\n", point->y);
    }

    close(sockfd);
    return NULL;
}

int main() {
    Point point;
    point.x = 0;
    point.y = 0;
    pthread_t thread;
    pthread_create(&thread, NULL, move_rc_vehicle, (void*)&point);
    pthread_join(thread, NULL);
    return 0;
}