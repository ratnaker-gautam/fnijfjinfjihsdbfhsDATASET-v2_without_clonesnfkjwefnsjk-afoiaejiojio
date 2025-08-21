//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_IPS 256
#define MAX_PORTS 65536

struct ip_port {
    uint32_t ip;
    uint16_t port;
};

struct topology_map {
    struct ip_port ips[MAX_IPS];
    int num_ips;
};

struct topology_mapper {
    int sockfd;
    struct topology_map map;
};

int create_socket() {
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

void init_topology_map(struct topology_map *map) {
    memset(map, 0, sizeof(*map));
}

void add_ip_port_to_map(struct topology_map *map, uint32_t ip, uint16_t port) {
    if (map->num_ips == MAX_IPS) {
        return;
    }

    map->ips[map->num_ips].ip = ip;
    map->ips[map->num_ips].port = port;
    map->num_ips++;
}

void init_topology_mapper(struct topology_mapper *mapper) {
    mapper->sockfd = create_socket();
    init_topology_map(&mapper->map);
}

void destroy_topology_mapper(struct topology_mapper *mapper) {
    close(mapper->sockfd);
}

void send_probe(struct topology_mapper *mapper, uint32_t ip, uint16_t port) {
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = ip;
    addr.sin_port = htons(port);

    char *data = "probe";
    int len = strlen(data) + 1;
    int sent = sendto(mapper->sockfd, data, len, 0, (struct sockaddr *)&addr, sizeof(addr));
    if (sent == -1) {
        perror("sendto");
    }
}

void scan_network(struct topology_mapper *mapper) {
    for (uint32_t ip = 0; ip < htonl(INADDR_BROADCAST); ip++) {
        for (uint16_t port = 0; port < MAX_PORTS; port++) {
            send_probe(mapper, ip, port);
        }
    }
}

void receive_responses(struct topology_mapper *mapper) {
    struct sockaddr_in addr;
    socklen_t addr_len = sizeof(addr);
    char buf[1024];

    while (true) {
        int received = recvfrom(mapper->sockfd, buf, sizeof(buf), 0, (struct sockaddr *)&addr, &addr_len);
        if (received == -1) {
            perror("recvfrom");
            break;
        }

        add_ip_port_to_map(&mapper->map, addr.sin_addr.s_addr, addr.sin_port);
    }
}

void print_topology_map(struct topology_map *map) {
    for (int i = 0; i < map->num_ips; i++) {
        char ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &map->ips[i].ip, ip, sizeof(ip));
        printf("%s:%u\n", ip, map->ips[i].port);
    }
}

int main() {
    struct topology_mapper mapper;
    init_topology_mapper(&mapper);
    scan_network(&mapper);
    receive_responses(&mapper);
    print_topology_map(&mapper.map);
    destroy_topology_mapper(&mapper);
    return 0;
}