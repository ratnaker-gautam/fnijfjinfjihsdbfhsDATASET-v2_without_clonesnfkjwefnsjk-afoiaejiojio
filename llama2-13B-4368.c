//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <pthread.h>

#define PORT_RANGE 1024
#define THREAD_COUNT 5

struct target_host {
    char *host;
    int port;
};

struct thread_data {
    int sock;
    struct target_host *target;
};

void *scan_port(void *data) {
    struct thread_data *td = data;
    int sock = td->sock;
    struct target_host *target = td->target;

    // Send a SYN packet to the target host and port
    char *packet = (char *) malloc(1024);
    packet[0] = 0x12; // SYN packet
    packet[1] = 0x01; // source port
    packet[2] = 0x00; // destination port
    packet[3] = 0x00; // sequence number
    packet[4] = 0x00; // acknowledgement number
    packet[5] = 0x12; // window size
    packet[6] = 0x00; // checksum
    packet[7] = 0x01; // urgent pointer

    sendto(sock, packet, 8, 0, (struct sockaddr *) &target->host, target->port);

    // Receive the response packet
    char buffer[1024];
    recvfrom(sock, buffer, 1024, 0, (struct sockaddr *) &target->host, &target->port);

    // Check if the port is open
    if (buffer[0] == 0x12) {
        printf("Port %d is open on %s\n", target->port, target->host);
    } else {
        printf("Port %d is closed on %s\n", target->port, target->host);
    }

    free(packet);
    close(sock);
    pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <target_host> <port_range>\n", argv[0]);
        return 1;
    }

    // Initialize the target host and port range
    struct target_host *targets = malloc(THREAD_COUNT * sizeof(struct target_host));
    int port_range = atoi(argv[1]);

    // Create threads for each target host and port
    pthread_t threads[THREAD_COUNT];
    for (int i = 0; i < THREAD_COUNT; i++) {
        targets[i].host = argv[i + 1];
        targets[i].port = (i * port_range) / THREAD_COUNT;

        pthread_create(&threads[i], NULL, scan_port, (void *) &targets[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    free(targets);
    return 0;
}