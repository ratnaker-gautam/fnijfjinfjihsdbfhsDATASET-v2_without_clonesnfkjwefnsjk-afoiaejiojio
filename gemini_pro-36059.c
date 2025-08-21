//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: Sherlock Holmes
// A Sherlock-esque Network Topology Mapper

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

// Function to deduce the IP address of a host
char *deduceIP(char *hostname) {
    struct sockaddr_in addr;
    int status = inet_pton(AF_INET, hostname, &addr.sin_addr);
    if (status == 1) {
        return inet_ntoa(addr.sin_addr);
    } else {
        return NULL;
    }
}

// Function to map the network topology
void mapTopology(char *seedIP) {
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(53);
    addr.sin_addr.s_addr = inet_addr(seedIP);

    // Send a DNS query to the seed IP
    char *query = "www.google.com";
    sendto(sockfd, query, strlen(query), 0, (struct sockaddr *) &addr, sizeof(addr));

    // Receive the DNS response and parse the IP addresses
    char buffer[1024];
    recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *) &addr, (socklen_t *) sizeof(addr));

    char *start = buffer;
    while ((start = strstr(start, "A ")) != NULL) {
        char *ip = start + 3;
        char *end = strchr(ip, '\n');
        printf("Discovered IP: %.*s\n", end - ip, ip);
        start = end;
    }

    // Recursively map the discovered IPs
    start = buffer;
    while ((start = strstr(start, "CNAME ")) != NULL) {
        char *hostname = start + 7;
        char *end = strchr(hostname, '\n');
        char *ip = deduceIP(hostname);
        if (ip != NULL) {
            printf("Discovered IP: %s\n", ip);
            mapTopology(ip);
        }
        start = end;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <seed_ip>\n", argv[0]);
        return 1;
    }

    printf("Good day, my fellow network analyst.\n");
    printf("Allow me to deduce the network topology using my impeccable deductive skills.\n");

    mapTopology(argv[1]);

    printf("The investigation is complete. The network topology has been mapped.\n");
    printf("Feel free to consult this data for your future inquiries.\n");

    return 0;
}