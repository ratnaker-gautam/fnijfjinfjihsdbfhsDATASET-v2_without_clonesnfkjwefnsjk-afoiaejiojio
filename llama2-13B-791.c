//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024  // range of ports to scan
#define MAX_HOSTS 1024    // maximum number of hosts to scan

struct host_info {
    int port;
    int status;
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct host_info *host_list = (struct host_info *)calloc(MAX_HOSTS, sizeof(struct host_info));
    if (!host_list) {
        perror("memory allocation failed");
        exit(EXIT_FAILURE);
    }

    int i = 0;
    for (i = 0; i < MAX_HOSTS; i++) {
        host_list[i].port = 0;
        host_list[i].status = 0;
    }

    srand(time(NULL));

    // scan for open ports
    for (i = 0; i < MAX_HOSTS; i++) {
        struct sockaddr_in server_addr;
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(rand() % PORT_RANGE + 1);
        inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

        int connect_status = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));
        if (connect_status < 0) {
            perror("connect failed");
            continue;
        }

        host_list[i].port = ntohs(server_addr.sin_port);
        host_list[i].status = 1;

        char buffer[1024];
        recv(sock, buffer, 1024, 0);
        if (buffer[0] == 'A') {
            host_list[i].status = 2; // open port
        } else {
            host_list[i].status = 0; // closed port
        }

        close(sock);
    }

    // print results
    for (i = 0; i < MAX_HOSTS; i++) {
        if (host_list[i].status == 2) {
            printf("Port %d is open on 127.0.0.1\n", host_list[i].port);
        }
    }

    free(host_list);
    return 0;
}