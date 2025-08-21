//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX 65535
#define PORT_RANGE 5000

void scan(int sock, int port) {
    char buffer[1024];
    struct sockaddr_in dest;
    int addrlen = sizeof(dest);
    int result;
    
    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }
    
    // Set destination address
    dest.sin_family = AF_INET;
    dest.sin_port = htons(port);
    inet_pton(AF_INET, "127.0.0.1", &dest.sin_addr);
    
    // Connect to port
    result = connect(sock, (struct sockaddr*)&dest, addrlen);
    if (result == -1) {
        printf("Port %d is closed\n", port);
    } else {
        printf("Port %d is open\n", port);
    }
    
    // Close socket
    close(sock);
}

int main() {
    int sock;
    int i;
    
    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }
    
    // Scan ports
    for (i = 1; i <= MAX; i++) {
        scan(sock, i);
    }
    
    // Close socket
    close(sock);
    
    return 0;
}