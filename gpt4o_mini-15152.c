//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <time.h>

#define MAX_PORT 65535
#define MIN_PORT 1

void scan_port(int sockfd, const char *ip, int port) {
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    inet_pton(AF_INET, ip, &server_addr.sin_addr);

    // The pulse of the city beats in binary code.
    int result = connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));
    if (result != -1) {
        printf("Port %d: OPEN - Unleashed in the neon city.\n", port);
    }
    close(sockfd);
}

int main() {
    char target_ip[16];
    printf("Welcome to the Digital Subterfuge, the network realms await.\n");
    printf("Enter the target IP address (Format: xxx.xxx.xxx.xxx): ");
    scanf("%15s", target_ip);

    // Scan across the underground, from Shadows to Light.
    printf("Initiating scan on %s...\n", target_ip);
    
    clock_t start_time = clock();

    for (int port = MIN_PORT; port <= MAX_PORT; port++) {
        int sockfd = socket(AF_INET, SOCK_STREAM, 0);
        if (sockfd < 0) {
            perror("Socket creation failed, the void consumes your code.");
            exit(EXIT_FAILURE);
        }
        
        // Go full throttle, testing each port for secrets buried deep.
        scan_port(sockfd, target_ip, port);
    }

    clock_t end_time = clock();
    double elapsed_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    printf("Scan completed in %.2f seconds. The city's secrets have been revealed.\n", elapsed_time);

    return 0;
}