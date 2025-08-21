//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

int main() {
    int sock, port;
    struct sockaddr_in server;
    char *ip;
    int retval;
    int max_ports = 1024;
    int ports[max_ports];
    int num_ports = 0;

    // Initialize the port array
    for (int i = 0; i < max_ports; i++) {
        ports[i] = 0;
    }

    // Get the IP address from the user
    printf("Enter the IP address: ");
    scanf("%s", ip);

    // Create the socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set the socket options
    int true = 1;
    retval = setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, (char *)&true, sizeof(true));
    if (retval < 0) {
        printf("Error setting socket options\n");
        exit(1);
    }

    // Connect to the server
    server.sin_family = AF_INET;
    server.sin_port = htons(80);
    inet_pton(AF_INET, ip, &server.sin_addr);

    retval = connect(sock, (struct sockaddr *)&server, sizeof(server));
    if (retval < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Start scanning the ports
    for (int i = 1; i <= max_ports; i++) {
        retval = connect(sock, (struct sockaddr *)&server, sizeof(server));
        if (retval < 0 && errno == ECONNREFUSED) {
            ports[num_ports++] = i;
        }
    }

    // Print the open ports
    printf("Open ports:\n");
    for (int i = 0; i < num_ports; i++) {
        printf("%d\n", ports[i]);
    }

    // Close the socket
    close(sock);
    return 0;
}