//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT_RANGE_MIN 1
#define PORT_RANGE_MAX 65535
#define THREAD_COUNT 10
#define BUFFER_SIZE 1024

struct hostent *gethostbyname(const char *name);
int connect(int sockfd, const struct sockaddr *addr, socklen_t addrlen);

void *scan_ports(void *arg) {
    int sockfd;
    struct sockaddr_in server_addr;
    int port;

    char *ip_address = (char *) arg;
    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT_RANGE_MIN);
    inet_pton(AF_INET, ip_address, &server_addr.sin_addr);

    for (port = PORT_RANGE_MIN; port <= PORT_RANGE_MAX; port++) {
        server_addr.sin_port = htons(port);
        sockfd = socket(AF_INET, SOCK_STREAM, 0);

        if (sockfd == -1) {
            perror("socket");
            continue;
        }

        if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr))!= -1) {
            printf("Port %d is open\n", port);
            close(sockfd);
        } else {
            printf("Port %d is closed\n", port);
            close(sockfd);
        }
    }

    return NULL;
}

int main(int argc, char **argv) {
    char *ip_address;
    pthread_t threads[THREAD_COUNT];

    if (argc!= 2) {
        printf("Usage: %s <IP address>\n", argv[0]);
        return 1;
    }

    ip_address = argv[1];

    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_create(&threads[i], NULL, scan_ports, (void *) ip_address);
    }

    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}