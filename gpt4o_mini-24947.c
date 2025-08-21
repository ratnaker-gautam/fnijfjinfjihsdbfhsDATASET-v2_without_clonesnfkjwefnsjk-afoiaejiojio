//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_AP 100
#define SIGNAL_THRESHOLD -70

typedef struct {
    char ssid[32];
    int signal_strength;
    char encryption[32];
} AccessPoint;

void analyze_signal_strengths(AccessPoint ap_arr[], int count);
void display_access_points(AccessPoint ap_arr[], int count);
void filter_access_points(AccessPoint ap_arr[], int count);
void sort_access_points(AccessPoint ap_arr[], int count);
void mock_scan_networks(AccessPoint ap_arr[], int *count);

int main() {
    AccessPoint access_points[MAX_AP];
    int ap_count = 0;
    
    mock_scan_networks(access_points, &ap_count);

    printf("Detected Access Points:\n");
    display_access_points(access_points, ap_count);
    
    printf("\nAnalyzing signal strengths...\n");
    analyze_signal_strengths(access_points, ap_count);
    
    printf("\nFiltering strong signals (above threshold: %d dBm)...\n", SIGNAL_THRESHOLD);
    filter_access_points(access_points, ap_count);
    
    printf("\nSorting Access Points by signal strength:\n");
    sort_access_points(access_points, ap_count);
    
    printf("Sorted Access Points:\n");
    display_access_points(access_points, ap_count);

    return 0;
}

void mock_scan_networks(AccessPoint ap_arr[], int *count) {
    // This function simulates a network scan by generating random access points
    *count = 10; // Simulate 10 access points

    const char *sample_ssids[] = {
        "Home_Network",
        "Work_Network",
        "Guest_Network",
        "Cafe_WiFi",
        "Library_WiFi",
        "Mall_WiFi",
        "Airport_WiFi",
        "Hotel_WiFi",
        "Gym_WiFi",
        "Neighborhood_Network"
    };

    const char *encryption_types[] = {
        "WPA2",
        "WPA",
        "WEP",
        "Open"
    };
    
    srand((unsigned int)time(NULL)); // Seed for random number generation

    for(int i = 0; i < *count; i++) {
        strcpy(ap_arr[i].ssid, sample_ssids[i]);
        ap_arr[i].signal_strength = (rand() % 50) - 100; // Generates signal strength from -100 to -50
        strcpy(ap_arr[i].encryption, encryption_types[rand() % 4]);
    }
}

void analyze_signal_strengths(AccessPoint ap_arr[], int count) {
    int strong = 0, weak = 0;

    for(int i = 0; i < count; i++) {
        if (ap_arr[i].signal_strength > SIGNAL_THRESHOLD) {
            strong++;
        } else {
            weak++;
        }
    }

    printf("Total Strong Signals (above %d dBm): %d\n", SIGNAL_THRESHOLD, strong);
    printf("Total Weak Signals (below %d dBm): %d\n", SIGNAL_THRESHOLD, weak);
}

void filter_access_points(AccessPoint ap_arr[], int count) {
    printf("Strong Access Points:\n");
    for(int i = 0; i < count; i++) {
        if (ap_arr[i].signal_strength > SIGNAL_THRESHOLD) {
            printf("SSID: %s, Signal Strength: %d dBm, Encryption: %s\n",
                   ap_arr[i].ssid, ap_arr[i].signal_strength, ap_arr[i].encryption);
        }
    }
}

void sort_access_points(AccessPoint ap_arr[], int count) {
    // Simple bubble sort
    for(int i = 0; i < count - 1; i++) {
        for(int j = 0; j < count - i - 1; j++) {
            if (ap_arr[j].signal_strength < ap_arr[j + 1].signal_strength) {
                AccessPoint temp = ap_arr[j];
                ap_arr[j] = ap_arr[j + 1];
                ap_arr[j + 1] = temp;
            }
        }
    }
}

void display_access_points(AccessPoint ap_arr[], int count) {
    for(int i = 0; i < count; i++) {
        printf("SSID: %s, Signal Strength: %d dBm, Encryption: %s\n",
               ap_arr[i].ssid, ap_arr[i].signal_strength, ap_arr[i].encryption);
    }
}