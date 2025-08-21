//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <linux/wireless.h>
#include <sys/ioctl.h>
#include <errno.h>
#include <arpa/inet.h>
#include <net/ethernet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <ifaddrs.h>
#include <time.h>

#define MAX_SSID_LENGTH 32
#define MAX_RESULTS 100

struct wireless_info {
    char ssid[MAX_SSID_LENGTH];
    int signal_strength;
    unsigned char bssid[6];
};

void scan_networks(struct wireless_info *results, int *count) {
    int sock;
    struct iwreq wrq;
    struct iw_scan_req scan_req;
    struct ifreq ifr;
    
    memset(&wrq, 0, sizeof(wrq));
    memset(&scan_req, 0, sizeof(scan_req));
    memset(&ifr, 0, sizeof(ifr));
    char interface[] = "wlan0";  // Change to your wireless interface
    strncpy(ifr.ifr_name, interface, IFNAMSIZ);
    
    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }
    
    // Set up the interface
    if (ioctl(sock, SIOCGIWSCAN, &ifr) < 0) {
        perror("Failed to get scan results");
        close(sock);
        exit(EXIT_FAILURE);
    }
    
    wrq.u.data.pointer = &scan_req;
    wrq.u.data.length = sizeof(scan_req);
    wrq.u.data.flags = 0;
    
    if (ioctl(sock, SIOCSIWSCAN, &wrq) < 0) {
        perror("Failed to initiate scan");
    }
    
    sleep(5);  // Wait for scan to complete
    
    wrq.u.data.pointer = results;  // Point to our results storage
    wrq.u.data.length = sizeof(struct wireless_info) * MAX_RESULTS;
    
    if (ioctl(sock, SIOCGIWSCAN, &wrq) < 0) {
        perror("Failed to get scan results");
    }

    *count = wrq.u.data.length / sizeof(struct wireless_info);
    
    close(sock);
}

void print_results(struct wireless_info *results, int count) {
    printf("\nAvailable Networks:\n");
    printf("------------------------------------------\n");
    printf("%-32s %-10s %-20s\n", "SSID", "Signal", "BSSID");
    printf("------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        char bssid[18];
        snprintf(bssid, sizeof(bssid), "%02x:%02x:%02x:%02x:%02x:%02x",
                 results[i].bssid[0], results[i].bssid[1],
                 results[i].bssid[2], results[i].bssid[3],
                 results[i].bssid[4], results[i].bssid[5]);
        
        printf("%-32s %-10d %-20s\n", results[i].ssid, results[i].signal_strength, bssid);
    }

    printf("------------------------------------------\n");
}

int main() {
    struct wireless_info results[MAX_RESULTS];
    int count = 0;

    scan_networks(results, &count);

    if (count > 0) {
        print_results(results, count);
    } else {
        printf("No networks found.\n");
    }

    return 0;
}