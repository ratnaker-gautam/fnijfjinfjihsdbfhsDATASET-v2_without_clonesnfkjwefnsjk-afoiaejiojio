//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_THREADS 100
#define PORT_RANGE_MIN 1
#define PORT_RANGE_MAX 65535

struct hostent *gethostbyname(const char *name);
int connect(int sockfd, const struct sockaddr *addr, socklen_t addrlen);

void *scan_ports(void *arg) {
    char *ip_address = (char *) arg;
    int sockfd, port;

    for (port = PORT_RANGE_MIN; port <= PORT_RANGE_MAX; port++) {
        sockfd = socket(AF_INET, SOCK_STREAM, 0);

        if (sockfd == -1) {
            printf("Error: Failed to create socket\n");
            exit(1);
        }

        struct sockaddr_in server_addr;
        memset(&server_addr, 0, sizeof(server_addr));
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        inet_pton(AF_INET, ip_address, &server_addr.sin_addr);

        if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) == 0) {
            printf("Port %d is open on %s\n", port, ip_address);
            close(sockfd);
        } else {
            printf("Port %d is closed on %s\n", port, ip_address);
            close(sockfd);
        }
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage:./port_scanner <IP Address>\n");
        exit(1);
    }

    char *ip_address = argv[1];

    pthread_t threads[MAX_THREADS];
    int rc;
    int i;

    for (i = 0; i < MAX_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, scan_ports, (void *) ip_address);

        if (rc) {
            printf("Error: Failed to create thread, %d\n", rc);
            exit(1);
        }
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}