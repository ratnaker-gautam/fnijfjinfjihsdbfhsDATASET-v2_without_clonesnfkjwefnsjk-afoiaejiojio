//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

#define PORT_RANGE 1024
#define HOST_MAX_LEN 100

struct host_info {
    int port;
    int status;
};

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <host_ip>\n", argv[0]);
        return 1;
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        return 2;
    }

    struct host_info *hosts = calloc(PORT_RANGE, sizeof(struct host_info));
    if (hosts == NULL) {
        perror("calloc failed");
        close(sock);
        return 3;
    }

    char *host_ip = argv[1];
    char *host_port_str = "1-65535";
    int host_port = atoi(host_port_str);

    int port = 0;
    int status = 0;

    // Randomize the scanning pace
    srand(time(NULL));

    for (int i = 0; i < PORT_RANGE; i++) {
        port = rand() % host_port + 1;
        status = 0;

        // Send a SYN packet to the target port
        struct sockaddr_in server_addr;
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(port);
        inet_pton(AF_INET, host_ip, &server_addr.sin_addr);

        if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            status = 1;
        }

        hosts[i].port = port;
        hosts[i].status = status;

        // Update the progress bar
        printf("\rScanning port %d...", port);
        fflush(stdout);
    }

    // Print the results
    printf("\n");
    for (int i = 0; i < PORT_RANGE; i++) {
        printf("Port %d: %s\n", hosts[i].port, (hosts[i].status == 0) ? "open" : "closed");
    }

    // Clean up
    close(sock);
    free(hosts);

    return 0;
}