//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_HOSTNAME_LEN 1024
#define MAX_PORTS 65536

struct host_info {
    char hostname[MAX_HOSTNAME_LEN];
    int port;
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct host_info *hosts = malloc(MAX_PORTS * sizeof(struct host_info));
    if (hosts == NULL) {
        perror("memory allocation failed");
        exit(EXIT_FAILURE);
    }

    int i = 0;
    while (i < MAX_PORTS) {
        char hostname[MAX_HOSTNAME_LEN];
        int port = rand() % 65536 + 1;
        inet_pton(AF_INET, "127.0.0.1", &(hosts[i].hostname));
        hosts[i].port = port;
        i++;
    }

    for (int j = 0; j < MAX_PORTS; j++) {
        struct sockaddr_in serv_addr;
        memset(&serv_addr, 0, sizeof(serv_addr));
        serv_addr.sin_family = AF_INET;
        serv_addr.sin_port = htons(hosts[j].port);
        inet_pton(AF_INET, hosts[j].hostname, &serv_addr.sin_addr);

        if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
            perror("connect failed");
            continue;
        }

        printf("Connected to %s on port %d\n", hosts[j].hostname, hosts[j].port);

        // Send some data to the server
        char send_buf[] = "Hello, server!";
        send(sock, send_buf, strlen(send_buf), 0);

        // Receive data from the server
        char recv_buf[1024];
        recv(sock, recv_buf, 1024, 0);

        // Print the received data
        printf("Received from %s on port %d: %s\n", hosts[j].hostname, hosts[j].port, recv_buf);

        // Close the connection
        close(sock);
    }

    free(hosts);
    return 0;
}