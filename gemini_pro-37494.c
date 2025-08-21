//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include <netdb.h>

#define MAX_HOSTS 1024

struct host {
    char *name;
    char *ip;
    struct host *next;
};

struct host *hosts = NULL;

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <network address>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *network_address = argv[1];

    // Get the network mask for the given network address.
    struct in_addr network_mask;
    if (inet_pton(AF_INET, network_address, &network_mask) != 1) {
        fprintf(stderr, "Invalid network address: %s\n", network_address);
        return EXIT_FAILURE;
    }

    // Get the broadcast address for the given network address.
    struct in_addr broadcast_address;
    broadcast_address.s_addr = network_mask.s_addr | ~htonl(INADDR_ANY);

    // Create a UDP socket.
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Set the broadcast option on the socket.
    int broadcast = 1;
    if (setsockopt(sockfd, SOL_SOCKET, SO_BROADCAST, &broadcast, sizeof(broadcast)) == -1) {
        perror("setsockopt");
        return EXIT_FAILURE;
    }

    // Send a broadcast message to the network.
    char *message = "Network Topology Mapper";
    struct sockaddr_in broadcast_addr;
    broadcast_addr.sin_family = AF_INET;
    broadcast_addr.sin_addr = broadcast_address;
    broadcast_addr.sin_port = htons(12345);
    if (sendto(sockfd, message, strlen(message), 0, (struct sockaddr *) &broadcast_addr, sizeof(broadcast_addr)) == -1) {
        perror("sendto");
        return EXIT_FAILURE;
    }

    // Receive responses from hosts on the network.
    struct sockaddr_in from_addr;
    socklen_t from_len = sizeof(from_addr);
    while (true) {
        char buffer[1024];
        int n = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *) &from_addr, &from_len);
        if (n == -1) {
            perror("recvfrom");
            break;
        }

        // Parse the response from the host.
        char *host_name = inet_ntoa(from_addr.sin_addr);
        char *host_ip = inet_ntoa(from_addr.sin_addr);

        // Add the host to the list of hosts.
        struct host *host = malloc(sizeof(struct host));
        host->name = strdup(host_name);
        host->ip = strdup(host_ip);
        host->next = hosts;
        hosts = host;
    }

    // Close the socket.
    close(sockfd);

    // Print the list of hosts.
    struct host *host = hosts;
    while (host != NULL) {
        printf("%s (%s)\n", host->name, host->ip);
        host = host->next;
    }

    // Free the list of hosts.
    host = hosts;
    while (host != NULL) {
        struct host *next = host->next;
        free(host->name);
        free(host->ip);
        free(host);
        host = next;
    }

    return EXIT_SUCCESS;
}