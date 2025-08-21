//Code Llama-13B DATASET v1.0 Category: Network Topology Mapper ; Style: futuristic
// Future-themed Network Topology Mapper
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <time.h>

#define MAX_HOSTNAME_LEN 256
#define MAX_IP_LEN 16

// Structure to store information about a host
struct host_info {
    char hostname[MAX_HOSTNAME_LEN];
    char ip[MAX_IP_LEN];
    struct host_info *next;
};

// Function to print the list of hosts
void print_hosts(struct host_info *head) {
    struct host_info *cur = head;
    while (cur != NULL) {
        printf("%s (%s)\n", cur->hostname, cur->ip);
        cur = cur->next;
    }
}

// Function to scan the network and get a list of hosts
struct host_info *scan_network(char *network) {
    struct host_info *head = NULL;
    struct host_info *cur = NULL;

    // Get the network address and mask
    struct in_addr netaddr;
    struct in_addr mask;
    inet_pton(AF_INET, network, &netaddr);
    inet_pton(AF_INET, "255.255.255.0", &mask);

    // Create a socket
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // Broadcast a packet to the network
    struct sockaddr_in broadcast;
    broadcast.sin_family = AF_INET;
    broadcast.sin_addr.s_addr = netaddr.s_addr | ~mask.s_addr;
    broadcast.sin_port = htons(13579);
    sendto(sock, "Hello, Network!", strlen("Hello, Network!"), 0, (struct sockaddr *)&broadcast, sizeof(broadcast));

    // Wait for replies
    struct sockaddr_in sender;
    socklen_t sender_len = sizeof(sender);
    char buf[1024];
    while (1) {
        int n = recvfrom(sock, buf, sizeof(buf), 0, (struct sockaddr *)&sender, &sender_len);
        if (n < 0) {
            perror("recvfrom");
            exit(1);
        }
        if (strcmp(buf, "Hello, Network!") == 0) {
            // Get the hostname and IP address
            struct hostent *h = gethostbyaddr((char *)&sender.sin_addr, sizeof(sender.sin_addr), AF_INET);
            if (h == NULL) {
                perror("gethostbyaddr");
                exit(1);
            }
            char *hostname = h->h_name;
            char *ip = inet_ntoa(sender.sin_addr);

            // Add the host to the list
            if (head == NULL) {
                head = (struct host_info *)malloc(sizeof(struct host_info));
                cur = head;
            } else {
                cur->next = (struct host_info *)malloc(sizeof(struct host_info));
                cur = cur->next;
            }
            strcpy(cur->hostname, hostname);
            strcpy(cur->ip, ip);
            cur->next = NULL;
        }
    }

    // Close the socket
    close(sock);

    return head;
}

// Main function
int main(int argc, char **argv) {
    // Check the arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <network>\n", argv[0]);
        exit(1);
    }

    // Scan the network
    struct host_info *hosts = scan_network(argv[1]);

    // Print the list of hosts
    print_hosts(hosts);

    return 0;
}