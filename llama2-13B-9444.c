//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 // range of ports to scan
#define MAX_HOSTS 1000 // maximum number of hosts to scan

struct host_info {
    int port;
    int status;
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    struct host_info *hosts = calloc(MAX_HOSTS, sizeof(struct host_info));
    if (!hosts) {
        perror("calloc() failed");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < MAX_HOSTS; i++) {
        hosts[i].port = rand() % PORT_RANGE + 1; // choose a random port
        hosts[i].status = 0; // initialize status to 0
    }

    char *ips[] = {"127.0.0.1", "::1"}; // list of IP addresses to scan
    int ip_count = sizeof(ips) / sizeof(ips[0]);

    for (int i = 0; i < ip_count; i++) {
        struct sockaddr_in server_addr;
        memset(&server_addr, 0, sizeof(server_addr));
        server_addr.sin_family = AF_INET;
        server_addr.sin_addr.s_addr = inet_addr(ips[i]);
        server_addr.sin_port = htons(hosts[i].port);

        int connect_status = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
        if (connect_status < 0) {
            perror("connect() failed");
            continue;
        }

        struct timeval tv;
        tv.tv_sec = 2; // wait for 2 seconds
        tv.tv_usec = 0;

        fd_set read_fds;
        FD_ZERO(&read_fds);
        FD_SET(sock, &read_fds);

        select(sock + 1, &read_fds, NULL, NULL, &tv);

        if (FD_ISSET(sock, &read_fds)) {
            int bytes_received = recv(sock, NULL, 0, 0);
            if (bytes_received > 0) {
                hosts[i].status = 1; // mark as online
            }
        }

        close(sock);
    }

    for (int i = 0; i < MAX_HOSTS; i++) {
        if (hosts[i].status) {
            printf("%d is online\n", hosts[i].port);
        } else {
            printf("%d is offline\n", hosts[i].port);
        }
    }

    free(hosts);
    return 0;
}