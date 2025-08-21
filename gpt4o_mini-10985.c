//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <net/if.h>

#define MAX_AP 10
#define SIGNAL_THRESHOLD -70 // Threshold value for good signal
#define WILDERNESS_LOCATION "67.32.16.42" // Example location for data collection

typedef struct {
    char ssid[32];
    int signal_strength; // in dBm
} AccessPoint;

void scan_access_points(AccessPoint ap[], int *ap_count) {
    // Simulated access points in this barren world
    const char *mock_ssids[] = {
        "SURVIVAL_NET_ONE",
        "RADIO_WASTELAND",
        "FALLOUT_CONNECT",
        "ZOMBIE_MESH",
        "REMAINS_OF_WIFI",
        "LOST_SIGNAL",
        "HAUNTED_WIRELESS",
        "ABANDONED_FREQUENCIES",
        "DISTRESS_SIGNAL",
        "RESCUE_OPERATIONS"
    };

    const int mock_signal_strengths[] = {
        -65, -72, -85, -55, -90, -80, -60, -75, -100, -50
    };

    *ap_count = sizeof(mock_ssids) / sizeof(mock_ssids[0]);
    
    for (int i = 0; i < *ap_count; i++) {
        strncpy(ap[i].ssid, mock_ssids[i], sizeof(ap[i].ssid));
        ap[i].signal_strength = mock_signal_strengths[i];
    }
}

void display_signal_strength(AccessPoint ap[], int ap_count) {
    printf("=== Wi-Fi Signal Strength in the Wasteland ===\n");
    printf("Location: %s\n", WILDERNESS_LOCATION);
    printf("Yielding the remaining signals in this desolate region...\n");
    printf("------------------------------------------------\n");
    
    for (int i = 0; i < ap_count; i++) {
        printf("SSID: %-30s Strength: %3d dBm ", ap[i].ssid, ap[i].signal_strength);
        
        if (ap[i].signal_strength > SIGNAL_THRESHOLD) {
            printf(" (Good)\n");
        } else {
            printf(" (Weak)\n");
        }
    }
    printf("------------------------------------------------\n");
}

int main() {
    AccessPoint access_points[MAX_AP];
    int ap_count = 0;

    printf("Booting Wi-Fi signal analyzer...\n");
    sleep(2);

    scan_access_points(access_points, &ap_count);
    display_signal_strength(access_points, ap_count);
    
    printf("Analyzing the remnants of this post-apocalyptic void...\n");
    sleep(2);
    
    int good_signals = 0;
    for (int i = 0; i < ap_count; i++) {
        if (access_points[i].signal_strength > SIGNAL_THRESHOLD) {
            good_signals++;
        }
    }

    if (good_signals > 0) {
        printf("There are %d reliable connections to salvage in this wasteland!\n", good_signals);
    } else {
        printf("No strong signals detected. You are truly alone here...\n");
    }

    printf("Stay vigilant. Network activity can attract unwanted attention...\n");
    
    sleep(2);
    printf("Exiting signal analyzer... Goodbye, traveler.\n");
    return 0;
}