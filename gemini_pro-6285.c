//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <pthread.h>

// Structure to represent a network device
typedef struct NetworkDevice {
    char name[32]; // Name of the device
    char ip_address[32]; // IP address of the device
    char mac_address[32]; // MAC address of the device
    struct NetworkDevice *next; // Pointer to the next device in the list
} NetworkDevice;

// Structure to represent a network topology
typedef struct NetworkTopology {
    NetworkDevice *devices; // List of devices in the topology
    int num_devices; // Number of devices in the topology
} NetworkTopology;

// Function to create a new network device
NetworkDevice *create_network_device(char *name, char *ip_address, char *mac_address) {
    NetworkDevice *device = malloc(sizeof(NetworkDevice));
    strcpy(device->name, name);
    strcpy(device->ip_address, ip_address);
    strcpy(device->mac_address, mac_address);
    device->next = NULL;
    return device;
}

// Function to add a device to a network topology
void add_device_to_topology(NetworkTopology *topology, NetworkDevice *device) {
    if (topology->devices == NULL) {
        topology->devices = device;
    } else {
        NetworkDevice *current_device = topology->devices;
        while (current_device->next != NULL) {
            current_device = current_device->next;
        }
        current_device->next = device;
    }
    topology->num_devices++;
}

// Function to print a network topology
void print_network_topology(NetworkTopology *topology) {
    NetworkDevice *current_device = topology->devices;
    while (current_device != NULL) {
        printf("Name: %s\n", current_device->name);
        printf("IP Address: %s\n", current_device->ip_address);
        printf("MAC Address: %s\n\n", current_device->mac_address);
        current_device = current_device->next;
    }
}

// Function to scan a network for devices
void scan_network(NetworkTopology *topology) {
    // Create a socket
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
        perror("Error creating socket");
        exit(1);
    }

    // Set the socket options
    int broadcast_enable = 1;
    if (setsockopt(sock, SOL_SOCKET, SO_BROADCAST, &broadcast_enable, sizeof(broadcast_enable)) == -1) {
        perror("Error setting socket options");
        exit(1);
    }

    // Send a broadcast message to all devices on the network
    struct sockaddr_in broadcast_addr;
    memset(&broadcast_addr, 0, sizeof(broadcast_addr));
    broadcast_addr.sin_family = AF_INET;
    broadcast_addr.sin_addr.s_addr = inet_addr("255.255.255.255");
    broadcast_addr.sin_port = htons(54321);

    char broadcast_message[] = "Who are you?";
    if (sendto(sock, broadcast_message, strlen(broadcast_message), 0, (struct sockaddr *)&broadcast_addr, sizeof(broadcast_addr)) == -1) {
        perror("Error sending broadcast message");
        exit(1);
    }

    // Receive responses from devices on the network
    struct sockaddr_in sender_addr;
    socklen_t sender_addr_len = sizeof(sender_addr);
    char response[1024];

    while (1) {
        int recv_len = recvfrom(sock, response, sizeof(response), 0, (struct sockaddr *)&sender_addr, &sender_addr_len);
        if (recv_len == -1) {
            perror("Error receiving response");
            exit(1);
        }

        // Parse the response
        char *name = strtok(response, ",");
        char *ip_address = strtok(NULL, ",");
        char *mac_address = strtok(NULL, ",");

        // Create a new device and add it to the topology
        NetworkDevice *device = create_network_device(name, ip_address, mac_address);
        add_device_to_topology(topology, device);
    }

    // Close the socket
    close(sock);
}

// Main function
int main() {
    // Create a new network topology
    NetworkTopology topology;
    topology.devices = NULL;
    topology.num_devices = 0;

    // Scan the network for devices
    scan_network(&topology);

    // Print the network topology
    print_network_topology(&topology);

    return 0;
}