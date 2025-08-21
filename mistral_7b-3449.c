//MISTRAL-7B DATASET v1.0 Category: Port Scanner ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <time.h>

#define MAX_PORTS 65535
#define BUFFER_SIZE 1024
#define DELAY_BETWEEN_SCANS 100

int main() {
    int socket_desc, i, port, rand_sleep;
    struct sockaddr_in server;
    char buffer[BUFFER_SIZE];

    srand(time(NULL));

    socket_desc = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_desc == -1) {
        printf("Couldn't create socket");
        return -1;
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;

    for (port = 1; port <= MAX_PORTS; port++) {
        server.sin_port = htons(port);

        if (connect(socket_desc, (struct sockaddr *)&server, sizeof(server)) < 0) {
            continue;
        }

        memset(buffer, 0, BUFFER_SIZE);

        // Send a random string to the port
        snprintf(buffer, BUFFER_SIZE, "Randomly generated string of length %d", rand() % 100 + 10);
        send(socket_desc, buffer, strlen(buffer), 0);

        // Read response
        int bytes_received = recv(socket_desc, buffer, BUFFER_SIZE, 0);
        if (bytes_received > 0) {
            printf("Port %d open: received %d bytes: %s\n", port, bytes_received, buffer);
        }

        close(socket_desc);

        // Sleep for a random time between scans
        rand_sleep = rand() % (DELAY_BETWEEN_SCANS / 2) + (DELAY_BETWEEN_SCANS / 2);
        usleep(rand_sleep * 1000);
    }

    close(socket_desc);
    return 0;
}