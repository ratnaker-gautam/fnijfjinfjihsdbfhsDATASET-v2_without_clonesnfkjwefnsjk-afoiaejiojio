//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <errno.h>

#define MAX_SSID_LEN 32
#define MAX_SCAN_RESULTS 10

struct scan_result {
    char ssid[MAX_SSID_LEN];
    int signal_strength;
};

void print_scan_results(struct scan_result results[], int num_results) {
    printf("Scan results:\n");
    for (int i = 0; i < num_results; i++) {
        printf("%d. SSID: %s, Signal strength: %d\n", i+1, results[i].ssid, results[i].signal_strength);
    }
}

int main() {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(7);
    inet_pton(AF_INET, "255.255.255.255", &server_addr.sin_addr);

    struct scan_result results[MAX_SCAN_RESULTS];
    int num_results = 0;

    while (num_results < MAX_SCAN_RESULTS) {
        sendto(sock, "SCAN", strlen("SCAN"), 0, (struct sockaddr *)&server_addr, sizeof(server_addr));

        char buffer[1024];
        int len = recvfrom(sock, buffer, sizeof(buffer), 0, NULL, NULL);

        if (len > 0) {
            char *ssid_start = strstr(buffer, "SSID:");
            if (ssid_start!= NULL) {
                char *ssid_end = strchr(ssid_start, '\n');
                if (ssid_end!= NULL) {
                    *ssid_end = '\0';
                    strncpy(results[num_results].ssid, ssid_start + strlen("SSID:"), MAX_SSID_LEN);
                    results[num_results].signal_strength = atoi(strstr(buffer, "Signal strength:") + strlen("Signal strength:"));
                    num_results++;
                }
            }
        }
    }

    close(sock);

    if (num_results > 0) {
        print_scan_results(results, num_results);
    } else {
        printf("No wireless networks found\n");
    }

    return 0;
}