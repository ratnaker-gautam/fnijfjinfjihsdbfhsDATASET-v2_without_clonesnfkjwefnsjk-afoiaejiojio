//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <unistd.h>

#define MAX_PORT 65535
#define MIN_PORT 1

void scan_port(const char *ip_address, int port) {
    int socket_fd;
    struct sockaddr_in target;

    // Setting up the sockaddr_in structure
    target.sin_family = AF_INET;
    target.sin_port = htons(port);
    target.sin_addr.s_addr = inet_addr(ip_address);

    // Create a socket for scanning
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("Alas! The socket could not be created!");
        exit(EXIT_FAILURE);
    }

    // Attempt to connect to the target port
    int connection_status = connect(socket_fd, (struct sockaddr *)&target, sizeof(target));
    
    // Port scanning logic
    if (connection_status == 0) {
        printf("O, the port %d is open! A fair fortune upon thee!\n", port);
    } else {
        printf("Alas, the port %d remains closed, shrouded in mystery...\n", port);
    }

    // Close the socket
    close(socket_fd);
}

void print_intro() {
    printf("============================\n");
    printf("  The Port Scanning Drama   \n");
    printf("============================\n");
    printf("In fair Verona where we lay our scene,\n");
    printf("An IP address calls: \"Scan me, I plead!\"\n");
    printf("With ports to uncover and hearts full of dreams,\n");
    printf("Let us delve into the depths, indeed!\n\n");
}

void farewell() {
    printf("\nAs we part ways, remember this quest:\n");
    printf("For every open port, a chance to connect,\n");
    printf("But close thy eyes to the dangers reflected,\n");
    printf("In the whispers of networks, both kind and perplexed.\n");
}

int main(int argc, char *argv[]) {
    // Validate input parameters
    if (argc != 2) {
        printf("O, gentle user! Please provide but one IP address.\n");
        printf("Usage: %s <IP_ADDRESS>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *ip_address = argv[1];
    print_intro();

    // Scanning ports from MIN_PORT to MAX_PORT
    for (int port = MIN_PORT; port <= MAX_PORT; port++) {
        scan_port(ip_address, port);
    }

    farewell();
    return EXIT_SUCCESS;
}