//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/wait.h>

#define PORT_RANGE 1024-2048
#define THREAD_COUNT 4

struct target {
    int port;
    int socket;
};

void *scan_target(void *arg) {
    struct target *t = arg;
    int sock = t->socket;
    int port = t->port;

    // Send SYN packet to initiate connection
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);
    sendto(sock, NULL, 0, 0, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    // Receive response packet
    char buffer[1024];
    recvfrom(sock, buffer, 1024, 0, NULL, NULL);

    // Check if the port is open
    if (ntohs(get_port_from_packet(buffer)) == port) {
        printf("Port %d is open\n", port);
    } else {
        printf("Port %d is closed\n", port);
    }

    return NULL;
}

int get_port_from_packet(char *buffer) {
    // Parse the packet to get the source port
    struct sockaddr_in *packet_addr = (struct sockaddr_in *)&buffer[12];
    return ntohs(packet_addr->sin_port);
}

int main(int argc, char **argv) {
    pthread_t threads[THREAD_COUNT];
    struct target targets[THREAD_COUNT];

    // Initialize the targets and sockets
    for (int i = 0; i < THREAD_COUNT; i++) {
        targets[i].port = rand() % PORT_RANGE;
        targets[i].socket = socket(AF_INET, SOCK_STREAM, 0);
    }

    // Start the threads
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_create(&threads[i], NULL, scan_target, &targets[i]);
    }

    // Wait for the threads to finish
    for (int i = 0; i < THREAD_COUNT; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}