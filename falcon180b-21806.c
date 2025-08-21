//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>
#include <errno.h>

#define MAX_THREADS 100
#define MAX_PORTS 65535

struct port_t {
    int port;
    int status;
};

void *port_scanner(void *arg) {
    int sockfd, retval, i;
    struct sockaddr_in server_addr;
    struct port_t *ports = (struct port_t *)arg;
    char message[1024];

    for (i = 0; i < MAX_PORTS; i++) {
        if (ports[i].status == 0) {
            sockfd = socket(AF_INET, SOCK_STREAM, 0);
            if (sockfd == -1) {
                continue;
            }

            server_addr.sin_family = AF_INET;
            server_addr.sin_port = htons(i);
            inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

            retval = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

            if (retval == 0) {
                close(sockfd);
                ports[i].status = 1;
                sprintf(message, "Port %d is open\n", i);
                write(1, message, strlen(message));
            } else if (errno == ECONNREFUSED) {
                close(sockfd);
                ports[i].status = 2;
                sprintf(message, "Port %d is closed\n", i);
                write(1, message, strlen(message));
            } else {
                close(sockfd);
            }
        }
    }
}

int main() {
    int i, retval, num_threads;
    pthread_t threads[MAX_THREADS];
    struct port_t ports[MAX_PORTS];

    for (i = 0; i < MAX_PORTS; i++) {
        ports[i].port = i;
        ports[i].status = 0;
    }

    printf("Enter number of threads: ");
    scanf("%d", &num_threads);

    for (i = 0; i < num_threads; i++) {
        retval = pthread_create(&threads[i], NULL, port_scanner, (void *)&ports);
        if (retval!= 0) {
            printf("Error creating thread\n");
            exit(1);
        }
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}