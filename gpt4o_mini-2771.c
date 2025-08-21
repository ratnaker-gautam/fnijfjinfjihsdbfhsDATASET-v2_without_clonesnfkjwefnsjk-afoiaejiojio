//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT_START 1
#define PORT_END 65535
#define BUFFER_SIZE 1024

void displayBanner() {
    printf("*************************************\n");
    printf("*                                   *\n");
    printf("*       Retro C Port Scanner        *\n");
    printf("*         by OpenAI's Assistant     *\n");
    printf("*                                   *\n");
    printf("*************************************\n");
    printf("\n");
}

int scanPort(const char *ip, int port) {
    int sock;
    struct sockaddr_in server;

    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    
    if (inet_pton(AF_INET, ip, &server.sin_addr) <= 0) {
        printf("Invalid IP address: %s\n", ip);
        return -1;
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        return -1;
    }

    int result = connect(sock, (struct sockaddr *)&server, sizeof(server));
    close(sock);
    
    return (result == 0) ? 1 : 0;
}

void scanPorts(const char *ip) {
    printf("Scanning ports on %s...\n", ip);
    for (int port = PORT_START; port <= PORT_END; port++) {
        int status = scanPort(ip, port);
        if (status == 1) {
            printf("Port %d is open\n", port);
        }
    }
    printf("Scanning complete!\n");
}

int main() {
    char ip[INET_ADDRSTRLEN];

    displayBanner();
    printf("Please enter the IP address to scan: ");
    fgets(ip, sizeof(ip), stdin);
    ip[strcspn(ip, "\n")] = 0;  // Remove newline character

    scanPorts(ip);
    
    return 0;
}