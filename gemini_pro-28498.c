//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// A cheerful message to greet the user
#define GREETING "Howdy, wireless wanderer! Let's find some Wi-Fi magic!"

// A list of common Wi-Fi interfaces
#define INTERFACES "wlan0,wlp2s0,wlx00c0ca9de181"

// A command to scan for Wi-Fi networks
#define SCAN_CMD "iwlist %s scan | grep -A 4 ESSID"

// A function to print a network's details
void print_network(char *essid, char *quality, char *channel) {
  printf("Yay! Found a network called \"%s\"!\n", essid);
  printf("Signal strength: %s%%\n", quality);
  printf("Channel: %s\n", channel);
  printf("\n");
}

int main() {
  // Greet the user
  printf("%s\n", GREETING);

  // Get a list of Wi-Fi interfaces
  char *interfaces_list = strdup(INTERFACES);

  // Split the list into an array of interfaces
  char *interfaces_array[10];
  int num_interfaces = 0;
  char *token = strtok(interfaces_list, ",");
  while (token != NULL) {
    interfaces_array[num_interfaces++] = token;
    token = strtok(NULL, ",");
  }

  // Scan for networks on each interface
  for (int i = 0; i < num_interfaces; i++) {
    // Build the scan command
    char scan_cmd[100];
    sprintf(scan_cmd, SCAN_CMD, interfaces_array[i]);

    // Execute the scan command
    FILE *fp = popen(scan_cmd, "r");
    if (fp == NULL) {
      perror("popen");
      return EXIT_FAILURE;
    }

    // Parse the output of the scan command
    char line[100];
    while (fgets(line, sizeof(line), fp)) {
      // Extract the ESSID, quality, and channel from the line
      char essid[100], quality[10], channel[10];
      sscanf(line, "ESSID:\"%s\"", essid);
      sscanf(line, "Quality=%s/", quality);
      sscanf(line, "Channel:%s", channel);

      // Print the network's details
      print_network(essid, quality, channel);
    }

    // Close the file
    pclose(fp);
  }

  // Free the memory used by the interfaces list
  free(interfaces_list);

  // Say goodbye to the user
  printf("That's all, folks! Have a wireless-ful day!\n");

  return EXIT_SUCCESS;
}