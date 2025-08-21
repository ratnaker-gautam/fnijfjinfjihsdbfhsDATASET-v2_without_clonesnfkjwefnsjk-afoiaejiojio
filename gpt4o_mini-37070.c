//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PING_CMD "ping -c 4"
#define IPERF_CMD "iperf -c <SERVER_IP> -t 10 -f m" // Replace <SERVER_IP> with an actual server IP for bandwidth testing.

void monitor_ping(const char *target) {
    char command[256];
    snprintf(command, sizeof(command), "%s %s", PING_CMD, target);
    printf("\nPinging %s...\n", target);
    
    int ret = system(command);
    if (ret == -1) {
        perror("Error executing ping command");
        return;
    }
    printf("Ping monitoring completed.\n");
}

void monitor_bandwidth(const char *server_ip) {
    char command[256];
    snprintf(command, sizeof(command), "%s", IPERF_CMD);
    
    printf("\nMonitoring bandwidth to %s...\n", server_ip);
    
    int ret = system(command);
    if (ret == -1) {
        perror("Error executing iperf command");
        return;
    }
    printf("Bandwidth monitoring completed.\n");
}

void print_usage() {
    printf("Usage: qos_monitor <target-ip> <server-ip>\n");
    printf("Example: qos_monitor 8.8.8.8 192.168.1.1\n");
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        print_usage();
        return EXIT_FAILURE;
    }

    const char *target_ip = argv[1];
    const char *server_ip = argv[2];

    monitor_ping(target_ip);
    monitor_bandwidth(server_ip);

    return EXIT_SUCCESS;
}