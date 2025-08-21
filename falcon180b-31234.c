//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_PORTS 65535
#define THREADS 10

// Function to check if port is open
void *check_port(void *arg) {
    int port = *(int *)arg;
    int sock;
    struct sockaddr_in server_addr;
    int result;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error: Socket creation failed\n");
        return NULL;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    result = connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    if (result == -1) {
        printf("Port %d is closed\n", port);
    } else {
        printf("Port %d is open\n", port);
        close(sock);
    }

    return NULL;
}

int main() {
    pthread_t threads[THREADS];
    int ports[MAX_PORTS];
    int i, j;

    // Initialize ports array
    for (i = 0; i < MAX_PORTS; i++) {
        ports[i] = i;
    }

    // Create threads
    for (i = 0; i < THREADS; i++) {
        pthread_create(&threads[i], NULL, check_port, (void *)&ports[i * MAX_PORTS / THREADS]);
    }

    // Join threads
    for (i = 0; i < THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}