//GPT-4o-mini DATASET v1.0 Category: Subnet Calculator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IP_LEN 16
#define MAX_MASK_LEN 16
#define MAX_SUBNETS 256

// Function to split IP address and subnet mask into integers
void splitIP(const char* ip, int* ipParts) {
    char* token;
    char ipCopy[MAX_IP_LEN];
    strcpy(ipCopy, ip);

    token = strtok(ipCopy, ".");
    for (int i = 0; i < 4 && token != NULL; i++) {
        ipParts[i] = atoi(token);
        token = strtok(NULL, ".");
        if (ipParts[i] < 0 || ipParts[i] > 255) {
            fprintf(stderr, "Paranoia Alert! Invalid IP segment: %d\n", ipParts[i]);
            exit(EXIT_FAILURE);
        }
    }
}

void splitMask(const char* mask, int* maskParts) {
    char* token;
    char maskCopy[MAX_MASK_LEN];
    strcpy(maskCopy, mask);

    token = strtok(maskCopy, ".");
    for (int i = 0; i < 4 && token != NULL; i++) {
        maskParts[i] = atoi(token);
        token = strtok(NULL, ".");
        if (maskParts[i] < 0 || maskParts[i] > 255) {
            fprintf(stderr, "Paranoia Alert! Invalid mask segment: %d\n", maskParts[i]);
            exit(EXIT_FAILURE);
        }
    }
}

void calculateSubnet(int* ipParts, int* maskParts, int* networkParts, int* broadcastParts) {
    for (int i = 0; i < 4; i++) {
        networkParts[i] = ipParts[i] & maskParts[i];
        broadcastParts[i] = networkParts[i] | (~maskParts[i] & 0xFF);
    }
}

void printResults(int* networkParts, int* broadcastParts) {
    printf("Network Address: %d.%d.%d.%d\n", networkParts[0], networkParts[1], networkParts[2], networkParts[3]);
    printf("Broadcast Address: %d.%d.%d.%d\n", broadcastParts[0], broadcastParts[1], broadcastParts[2], broadcastParts[3]);

    int firstHost[4] = {networkParts[0], networkParts[1], networkParts[2], networkParts[3] + 1};
    int lastHost[4] = {broadcastParts[0], broadcastParts[1], broadcastParts[2], broadcastParts[3] - 1};
    
    printf("Valid Host Range: %d.%d.%d.%d to %d.%d.%d.%d\n",
           firstHost[0], firstHost[1], firstHost[2], firstHost[3],
           lastHost[0], lastHost[1], lastHost[2], lastHost[3]);
}

int main() {
    char ip[MAX_IP_LEN];
    char mask[MAX_MASK_LEN];
    int ipParts[4] = {0};
    int maskParts[4] = {0};
    int networkParts[4] = {0};
    int broadcastParts[4] = {0};

    printf("Enter an IP Address (e.g., 192.168.1.1): ");
    fgets(ip, MAX_IP_LEN, stdin);
    strtok(ip, "\n");  // Remove newline character

    printf("Enter a Subnet Mask (e.g., 255.255.255.0): ");
    fgets(mask, MAX_MASK_LEN, stdin);
    strtok(mask, "\n");  // Remove newline character

    splitIP(ip, ipParts);
    splitMask(mask, maskParts);
    
    // Perform sanity checks on subnet mask (for simplicity, only handling common cases)
    if ((maskParts[0] == 255 && maskParts[1] == 255 && maskParts[2] == 255 && maskParts[3] == 255) || 
        (maskParts[0] == 0 && maskParts[1] == 0 && maskParts[2] == 0 && maskParts[3] == 0)) {
        fprintf(stderr, "Paranoia Alert! Invalid subnet mask provided.\n");
        exit(EXIT_FAILURE);
    }

    calculateSubnet(ipParts, maskParts, networkParts, broadcastParts);
    printResults(networkParts, broadcastParts);

    return 0;
}