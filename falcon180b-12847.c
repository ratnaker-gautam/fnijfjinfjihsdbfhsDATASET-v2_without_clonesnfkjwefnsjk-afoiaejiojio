//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <math.h>

#define MAX_PORT 65535
#define MAX_THREADS 100
#define BUFFER_SIZE 1024

struct port_info {
    int port;
    char *service_name;
};

void *scan_port(void *param) {
    int sockfd, port = *(int *)param;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in server_addr;
    int addrlen = sizeof(server_addr);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        return NULL;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Port %d is closed\n", port);
        close(sockfd);
        return NULL;
    }

    if (getsockname(sockfd, (struct sockaddr *)&server_addr, &addrlen) == 0) {
        char *service = getservbyport(ntohs(server_addr.sin_port), "tcp");
        if (service == NULL) {
            printf("Port %d is open but service is unknown\n", port);
        } else {
            printf("Port %d is open and running %s\n", port, service);
        }
    } else {
        printf("Error getting socket name\n");
    }

    close(sockfd);
    return NULL;
}

int main() {
    int i, max_threads = MAX_THREADS;
    pthread_t threads[MAX_THREADS];

    for (i = 1; i <= MAX_PORT; i++) {
        if (i % 1000 == 0) {
            printf("Scanning port %d\n", i);
        }
        pthread_create(&threads[i % max_threads], NULL, scan_port, (void *)&i);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}