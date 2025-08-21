//GPT-4o-mini DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/ioctl.h>
#include <netinet/in.h>
#include <net/if.h>
#include <sys/socket.h>

#define MAX_INTERFACES 10
#define BUFFER_SIZE 256

typedef struct {
    char name[IFNAMSIZ];
    float download_speed; // in Mbps
    float upload_speed;   // in Mbps
    float latency;        // in ms
} InterfaceQoS;

void get_interface_qos(InterfaceQoS *iface) {
    // Simulate fetching QoS metrics
    // Replace this with actual measurements in a real application
    iface->download_speed = (rand() % 100) + (float)(rand() % 100) / 100; // Simulate download speed
    iface->upload_speed = (rand() % 100) + (float)(rand() % 100) / 100;   // Simulate upload speed
    iface->latency = (rand() % 50) + (float)(rand() % 100) / 100;          // Simulate latency
}

void display_qos_metrics(InterfaceQoS *iface, int num_interfaces) {
    printf("\n--- Network Quality of Service (QoS) Metrics ---\n");
    printf("| %-15s | %-15s | %-15s | %-10s |\n", "Interface", "Download (Mbps)", "Upload (Mbps)", "Latency (ms)");
    printf("|-----------------|-----------------|-----------------|-------------|\n");
    
    for (int i = 0; i < num_interfaces; i++) {
        printf("| %-15s | %-15.2f | %-15.2f | %-10.2f |\n",
               iface[i].name, iface[i].download_speed, iface[i].upload_speed, iface[i].latency);
        printf("|-----------------|-----------------|-----------------|-------------|\n");
    }
}

void list_interfaces(InterfaceQoS *iface, int *num_interfaces) {
    struct ifconf ifc;
    struct ifreq ifr[MAX_INTERFACES];
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    ifc.ifc_len = sizeof(ifr);
    ifc.ifc_req = ifr;

    if(ioctl(sockfd, SIOCGIFCONF, &ifc) == -1) {
        perror("ioctl");
        exit(EXIT_FAILURE);
    }

    *num_interfaces = ifc.ifc_len / sizeof(struct ifreq);
    for (int i = 0; i < *num_interfaces; i++) {
        strncpy(iface[i].name, ifr[i].ifr_name, IFNAMSIZ);
        get_interface_qos(&iface[i]);
    }

    close(sockfd);
}

int main() {
    InterfaceQoS interfaces[MAX_INTERFACES];
    int num_interfaces = 0;

    while (1) {
        list_interfaces(interfaces, &num_interfaces);
        display_qos_metrics(interfaces, num_interfaces);
        sleep(5); // Update metrics every 5 seconds
        system("clear"); // Clear console for better readability
    }

    return 0;
}