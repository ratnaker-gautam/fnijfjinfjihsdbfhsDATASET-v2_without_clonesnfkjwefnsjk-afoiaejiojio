//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <netdb.h>
#include <unistd.h>
#include <time.h>

#define MAX_REQUEST_LENGTH 1024
#define SERVER_PORT 80
#define SERVER_NAME "www.example.com"
#define QOS_INTERVAL_MS 1000

int main(int argc, char *argv[]) {
    int sock;
    struct addrinfo hints, *servinfo, *p;
    char s[MAX_REQUEST_LENGTH];
    int rv;
    int numbytes;
    struct timeval tv;
    fd_set readfds;
    int maxfd;
    int qos_interval_ms = QOS_INTERVAL_MS;
    int qos_interval_count = 0;
    int qos_interval_count_max = 10;

    FD_ZERO(&readfds);
    FD_SET(0, &readfds);
    FD_SET(sock, &readfds);
    maxfd = sock;

    while (1) {
        FD_ZERO(&readfds);
        FD_SET(0, &readfds);
        FD_SET(sock, &readfds);
        maxfd = sock;

        if (qos_interval_count == qos_interval_count_max) {
            gettimeofday(&tv, NULL);
            tv.tv_sec += qos_interval_ms / 1000;
            tv.tv_usec += (qos_interval_ms % 1000) * 1000;
            qos_interval_count = 0;
        }

        rv = select(maxfd + 1, &readfds, NULL, NULL, &tv);

        if (rv == -1) {
            perror("select");
            exit(1);
        }

        if (FD_ISSET(0, &readfds)) {
            fgets(s, MAX_REQUEST_LENGTH, stdin);
            send(sock, s, strlen(s), 0);
        }

        if (FD_ISSET(sock, &readfds)) {
            numbytes = recv(sock, s, MAX_REQUEST_LENGTH, 0);
            if (numbytes <= 0) {
                close(sock);
                exit(1);
            }
            printf("Received response: %s\n", s);
            qos_interval_count++;
        }
    }

    return 0;
}