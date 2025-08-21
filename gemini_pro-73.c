//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

// Define the maximum number of Wi-Fi networks to scan
#define MAX_NETWORKS 30

// Define the data structure to store the Wi-Fi network information
typedef struct {
  char ssid[33]; // The SSID of the Wi-Fi network
  int channel; // The channel of the Wi-Fi network
  int signal_strength; // The signal strength of the Wi-Fi network
} wifi_network;

// Function to scan for Wi-Fi networks
int scan_for_networks(wifi_network *networks) {
  // Open the Wi-Fi scanning interface
  FILE *fp = fopen("/proc/net/wireless", "r");
  if (fp == NULL) {
    perror("fopen");
    return -1;
  }

  // Skip the header line
  char line[1024];
  fgets(line, sizeof(line), fp);

  // Read the Wi-Fi network information
  int i = 0;
  while (fgets(line, sizeof(line), fp) != NULL && i < MAX_NETWORKS) {
    // Parse the Wi-Fi network information
    sscanf(line, "%*s %*s %*s %*s %*s %*s %*s %s %d %d", networks[i].ssid, &networks[i].channel, &networks[i].signal_strength);

    // Increment the counter
    i++;
  }

  // Close the Wi-Fi scanning interface
  fclose(fp);

  // Return the number of Wi-Fi networks found
  return i;
}

// Function to print the Wi-Fi network information
void print_networks(wifi_network *networks, int num_networks) {
  // Print the header
  printf("%-32s %-8s %-16s\n", "SSID", "Channel", "Signal Strength");

  // Print the Wi-Fi network information
  for (int i = 0; i < num_networks; i++) {
    printf("%-32s %-8d %-16d\n", networks[i].ssid, networks[i].channel, networks[i].signal_strength);
  }
}

// Main function
int main() {
  // Allocate memory for the Wi-Fi network information
  wifi_network networks[MAX_NETWORKS];

  // Scan for Wi-Fi networks
  int num_networks = scan_for_networks(networks);
  if (num_networks < 0) {
    perror("scan_for_networks");
    return EXIT_FAILURE;
  }

  // Print the Wi-Fi network information
  print_networks(networks, num_networks);

  // Free the memory allocated for the Wi-Fi network information
  free(networks);

  return EXIT_SUCCESS;
}