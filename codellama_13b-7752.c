//Code Llama-13B DATASET v1.0 Category: Network Topology Mapper ; Style: scientific
// C Network Topology Mapper Example Program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

// Define the network topology mapper structure
struct net_topo_map {
    char name[32];
    int num_devices;
    int num_links;
    struct device_info {
        char name[32];
        char ip_addr[32];
        char mac_addr[32];
    } devices[10];
    struct link_info {
        char src_dev[32];
        char dst_dev[32];
        char src_ip[32];
        char dst_ip[32];
    } links[10];
};

// Function to initialize the network topology mapper
void init_net_topo_map(struct net_topo_map *map) {
    map->num_devices = 0;
    map->num_links = 0;
}

// Function to add a device to the network topology mapper
void add_device(struct net_topo_map *map, char *name, char *ip_addr, char *mac_addr) {
    strcpy(map->devices[map->num_devices].name, name);
    strcpy(map->devices[map->num_devices].ip_addr, ip_addr);
    strcpy(map->devices[map->num_devices].mac_addr, mac_addr);
    map->num_devices++;
}

// Function to add a link to the network topology mapper
void add_link(struct net_topo_map *map, char *src_dev, char *dst_dev, char *src_ip, char *dst_ip) {
    strcpy(map->links[map->num_links].src_dev, src_dev);
    strcpy(map->links[map->num_links].dst_dev, dst_dev);
    strcpy(map->links[map->num_links].src_ip, src_ip);
    strcpy(map->links[map->num_links].dst_ip, dst_ip);
    map->num_links++;
}

// Function to print the network topology mapper
void print_net_topo_map(struct net_topo_map *map) {
    printf("Network Topology Mapper\n");
    printf("----------------------\n");
    printf("Devices:\n");
    for (int i = 0; i < map->num_devices; i++) {
        printf("  %s (%s, %s)\n", map->devices[i].name, map->devices[i].ip_addr, map->devices[i].mac_addr);
    }
    printf("Links:\n");
    for (int i = 0; i < map->num_links; i++) {
        printf("  %s -> %s (%s, %s)\n", map->links[i].src_dev, map->links[i].dst_dev, map->links[i].src_ip, map->links[i].dst_ip);
    }
}

// Example usage of the network topology mapper
int main() {
    struct net_topo_map map;
    init_net_topo_map(&map);
    add_device(&map, "router1", "192.168.1.1", "00:00:00:00:00:01");
    add_device(&map, "switch1", "192.168.1.2", "00:00:00:00:00:02");
    add_device(&map, "computer1", "192.168.1.3", "00:00:00:00:00:03");
    add_link(&map, "router1", "switch1", "192.168.1.1", "192.168.1.2");
    add_link(&map, "switch1", "computer1", "192.168.1.2", "192.168.1.3");
    print_net_topo_map(&map);
    return 0;
}