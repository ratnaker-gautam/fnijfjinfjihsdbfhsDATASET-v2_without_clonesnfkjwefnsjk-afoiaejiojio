//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

// Thread function to scan a single port
void *scan_port(void *arg) {
    int port = *(int *)arg;
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr.sin_port = htons(port);

    int res = connect(sockfd, (struct sockaddr *)&addr, sizeof(addr));
    if (res == 0) {
        printf("Port %d is open\n", port);
    } else {
        printf("Port %d is closed\n", port);
    }

    close(sockfd);
    return NULL;
}

int main() {
    // Create a thread pool
    pthread_t threads[100];

    // Create threads to scan each port
    for (int i = 0; i < 100; i++) {
        pthread_create(&threads[i], NULL, scan_port, (void *)&i);
    }

    // Join all threads
    for (int i = 0; i < 100; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}