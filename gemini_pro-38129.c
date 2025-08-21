//GEMINI-pro DATASET v1.0 Category: Port Scanner ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define MAX_PORTS 65535  // The vast expanse of the port realm

// Our sonar device, revealing open ports
int probePort(const char *ip, unsigned short port) {
    int socketFD;  // Our virtual sonar device
    struct sockaddr_in addr;  // Coordinates for our target port

    // Craft an IP address structure
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr(ip);

    // Summon our sonar device
    socketFD = socket(AF_INET, SOCK_STREAM, 0);

    // Connect to the distant port, sending our sonar pings
    int connectResult = connect(socketFD, (struct sockaddr *) &addr, sizeof(addr));

    // Sonar pings successful: this port is open and welcoming!
    if (connectResult == 0) {
        printf("Port %d: Open and ready for communication!\n", port);
        close(socketFD);  // Mission accomplished, we release our sonar
        return 0;
    }

    // Sonar pings fell flat: this port is tightly shut.
    close(socketFD);  // No need for the sonar anymore
    return 1;
}

// Our main port-scanning expedition
int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <IP Address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Uncharted waters await!
    const char *ip = argv[1];
    printf("Scanning IP Address: %s\n", ip);

    // Dive into the port realm, exploring every nook and cranny
    for (unsigned short port = 1; port <= MAX_PORTS; port++) {
        probePort(ip, port);
    }

    return 0;
}