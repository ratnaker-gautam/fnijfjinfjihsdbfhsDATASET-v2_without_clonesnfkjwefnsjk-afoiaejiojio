//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

// Function to convert an IP address from a string to a binary format
int ip_to_binary(char *ip, unsigned char *binary) {
    int i;
    char *p;

    // Split the IP address into four octets
    for (i = 0; i < 4; i++) {
        p = strtok(ip, ".");
        if (p == NULL) {
            return -1;
        }
        binary[i] = atoi(p);
        ip = NULL;
    }

    return 0;
}

// Function to convert an IP address from a binary format to a string
int binary_to_ip(unsigned char *binary, char *ip) {
    int i;

    // Convert each octet to a string and concatenate them
    for (i = 0; i < 4; i++) {
        sprintf(ip + strlen(ip), "%d", binary[i]);
        if (i < 3) {
            strcat(ip, ".");
        }
    }

    return 0;
}

// Function to print the network topology
void print_topology(unsigned char *binary, int num_ips) {
    int i, j;

    // Print the header
    printf("Network Topology\n");
    printf("IP Address\t\tMask\t\tGateway\n");

    // Print each IP address, mask, and gateway
    for (i = 0; i < num_ips; i++) {
        char ip[16];
        char mask[16];
        char gateway[16];

        // Convert the binary IP address to a string
        binary_to_ip(binary + i * 4, ip);

        // Calculate the mask
        for (j = 0; j < 4; j++) {
            if (binary[i * 4 + j] == 255) {
                mask[j] = '2';
                mask[j + 1] = '5';
                mask[j + 2] = '5';
                mask[j + 3] = '.';
            } else {
                mask[j] = '0';
                mask[j + 1] = '.';
            }
        }
        mask[15] = '\0';

        // Calculate the gateway
        for (j = 0; j < 4; j++) {
            if (binary[i * 4 + j] != 255) {
                gateway[j] = binary[i * 4 + j] + 1;
                gateway[j + 1] = '.';
            } else {
                gateway[j] = '0';
                gateway[j + 1] = '.';
            }
        }
        gateway[15] = '\0';

        // Print the IP address, mask, and gateway
        printf("%s\t\t%s\t\t%s\n", ip, mask, gateway);
    }
}

// Main function
int main() {
    int sockfd;
    struct sockaddr_in servaddr, cliaddr;

    // Create a UDP socket
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    // Set the server address
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servaddr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (const struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Receive data from the client
    char buffer[1024];
    int len = sizeof(cliaddr);
    int n = recvfrom(sockfd, buffer, sizeof(buffer), 0, (struct sockaddr *)&cliaddr, &len);
    if (n < 0) {
        perror("recvfrom");
        exit(1);
    }

    // Parse the data
    char *ip = strtok(buffer, ",");
    char *mask = strtok(NULL, ",");
    char *gateway = strtok(NULL, ",");

    // Convert the IP address, mask, and gateway to binary format
    unsigned char binary[12];
    if (ip_to_binary(ip, binary) < 0 || ip_to_binary(mask, binary + 4) < 0 || ip_to_binary(gateway, binary + 8) < 0) {
        printf("Invalid IP address, mask, or gateway\n");
        exit(1);
    }

    // Calculate the number of IP addresses in the network
    int num_ips = 0;
    for (int i = 0; i < 4; i++) {
        if (binary[i] != binary[i + 4]) {
            num_ips++;
        }
    }

    // Print the network topology
    print_topology(binary, num_ips);

    // Close the socket
    close(sockfd);

    return 0;
}