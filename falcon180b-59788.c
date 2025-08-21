//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

#define MAX_THREADS 10
#define BUFFER_SIZE 1024

int scan_port(int port, char *ip);
void *scan_thread(void *arg);

int main(int argc, char *argv[]) {
    int num_threads, i;
    char ip[16];
    char *ports = argv[1];

    if (argc!= 2) {
        printf("Usage: %s <ports>\n", argv[0]);
        return 1;
    }

    strcpy(ip, "127.0.0.1");
    num_threads = atoi(argv[2]);

    pthread_t threads[MAX_THREADS];
    int ports_list[MAX_THREADS];

    for (i = 0; i < num_threads; i++) {
        ports_list[i] = atoi(strtok(ports, ","));
    }

    for (i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, scan_thread, &ports_list[i]);
    }

    for (i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

void *scan_thread(void *arg) {
    int port = *((int *) arg);

    scan_port(port, "127.0.0.1");

    return NULL;
}

int scan_port(int port, char *ip) {
    int sockfd, ret;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error opening socket\n");
        return -1;
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    memcpy(&serv_addr.sin_addr.s_addr, ip, sizeof(ip));

    ret = connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr));
    if (ret == -1) {
        printf("Port %d is closed\n", port);
    } else {
        printf("Port %d is open\n", port);
    }

    close(sockfd);

    return 0;
}