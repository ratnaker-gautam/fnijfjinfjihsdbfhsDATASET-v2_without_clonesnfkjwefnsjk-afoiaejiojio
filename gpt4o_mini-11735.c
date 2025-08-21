//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/ip_icmp.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <errno.h>

#define TIMEOUT 1
#define BUFFER_SIZE 64
#define MAX_DEVICES 256

typedef struct {
    char ip_address[INET_ADDRSTRLEN];
    int reachable;
} Device;

typedef struct {
    Device devices[MAX_DEVICES];
    int device_count;
} NetworkMap;

void init_network_map(NetworkMap *map) {
    map->device_count = 0;
}

int add_device(NetworkMap *map, const char *ip_address, int reachable) {
    if (map->device_count >= MAX_DEVICES) {
        return -1; // Network map full
    }
    strcpy(map->devices[map->device_count].ip_address, ip_address);
    map->devices[map->device_count].reachable = reachable;
    map->device_count++;
    return 0; // Success
}

void print_network_map(const NetworkMap *map) {
    printf("Network Topology Map:\n");
    for (int i = 0; i < map->device_count; i++) {
        printf("Device IP: %s - Status: %s\n", 
               map->devices[i].ip_address, 
               map->devices[i].reachable ? "Reachable" : "Unreachable");
    }
}

unsigned short checksum(void *b, int len) {    
    unsigned short *buf = b;
    unsigned int sum = 0;
    unsigned short result;
    
    for (sum = 0; len > 1; len -= 2) {
        sum += *buf++;
    }
    if (len == 1) {
        sum += *(unsigned char *)buf;
    }
    
    sum = (sum >> 16) + (sum & 0xFFFF);
    sum += (sum >> 16);
    result = ~sum;
    return result;
}

int send_icmp_ping(const char *ip_address) {
    int sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return -1;
    }

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(ip_address);

    struct icmphdr icmp_hdr;
    icmp_hdr.type = ICMP_ECHO;
    icmp_hdr.code = 0;
    icmp_hdr.un.echo.id = getpid();
    icmp_hdr.un.echo.sequence = 1;
    icmp_hdr.checksum = checksum(&icmp_hdr, sizeof(icmp_hdr));
    
    sendto(sockfd, &icmp_hdr, sizeof(icmp_hdr), 0, (struct sockaddr *)&addr, sizeof(addr));
    close(sockfd);

    return 0; // Done sending
}

int receive_icmp_reply() {
    char buffer[BUFFER_SIZE];
    struct sockaddr_in addr;
    socklen_t addr_len = sizeof(addr);
    
    int sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return -1;
    }

    // Set timeout
    struct timeval timeout;
    timeout.tv_sec = TIMEOUT;
    timeout.tv_usec = 0;
    setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

    int bytes_received = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&addr, &addr_len);
    close(sockfd);

    if (bytes_received < 0) {
        return 0; // Timeout or error
    }
    return 1; // Reply received
}

void scan_network(NetworkMap *map, const char *ip_prefix) {
    char ip_address[INET_ADDRSTRLEN];
    for (int i = 1; i < 255; i++) {
        snprintf(ip_address, sizeof(ip_address), "%s.%d", ip_prefix, i);
        if (send_icmp_ping(ip_address) == 0) {
            if (receive_icmp_reply()) {
                add_device(map, ip_address, 1); // Reachable
            } else {
                add_device(map, ip_address, 0); // Unreachable
            }
        }
    }
}

int main() {
    NetworkMap network_map;
    init_network_map(&network_map);
    
    // Example IP prefix (change according to your network)
    const char *ip_prefix = "192.168.1";
    
    scan_network(&network_map, ip_prefix);
    
    print_network_map(&network_map);
    
    return 0;
}