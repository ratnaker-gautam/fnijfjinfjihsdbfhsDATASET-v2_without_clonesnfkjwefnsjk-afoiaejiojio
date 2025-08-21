//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>
#include <unistd.h>

#define PORT_RANGE 10000  // range of ports to scan (10000-20000)
#define HOST_ADDRESS "192.168.1.100" // target host IP address

struct port_stats {
    int port;
    int count;
};

int main() {
    struct sockaddr_in server_addr;
    socklen_t server_len = sizeof(server_addr);
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    int i = 0;
    struct port_stats stats[PORT_RANGE];

    // init server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(22); // use port 22 for SSH
    inet_pton(AF_INET, HOST_ADDRESS, &server_addr.sin_addr);

    // connect to target host
    connect(sock, (struct sockaddr *)&server_addr, server_len) == 0;

    // scan for open ports
    for (int port = 10000; port < PORT_RANGE; port++) {
        struct timespec ts;
        clock_gettime(CLOCK_MONOTONIC, &ts);
        int start_time = ts.tv_sec;

        // send SYN packet to target host
        sendto(sock, "Q", 1, 0, (struct sockaddr *)&server_addr, server_len);

        // wait for response or timeout
        clock_gettime(CLOCK_MONOTONIC, &ts);
        int end_time = ts.tv_sec;
        int elapsed_time = end_time - start_time;

        // check if response received within expected time
        if (elapsed_time < 3) {
            // port is open
            stats[i].port = port;
            stats[i].count = 1;
            i++;
        }
    }

    // display statistical results
    printf("Port Scan Results (%d ports scanned)\n", i);
    printf("----------------------------------------------\n");
    for (int i = 0; i < PORT_RANGE; i++) {
        if (stats[i].count > 0) {
            printf("%d: %d (open)\n", stats[i].port, stats[i].count);
        }
    }

    // close socket
    close(sock);

    return 0;
}