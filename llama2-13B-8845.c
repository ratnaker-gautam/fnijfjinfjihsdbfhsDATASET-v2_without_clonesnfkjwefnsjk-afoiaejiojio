//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PRINTER_PORT 9999
#define MAX_PRINTERS 10

struct printer_info {
    char *name;
    char *ip_addr;
    int port;
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct printer_info printers[MAX_PRINTERS];
    int i;

    // Initialize printers array
    for (i = 0; i < MAX_PRINTERS; i++) {
        printers[i].name = "Printer";
        printers[i].ip_addr = "192.168.1.100";
        printers[i].port = PRINTER_PORT;
    }

    // Listen for incoming connections
    listen(sock, 5);

    // Loop forever to handle incoming connections
    while (1) {
        // Accept incoming connection
        int client_sock = accept(sock, NULL, NULL);

        // Read printer name and IP address from client
        char buffer[1024];
        read(client_sock, buffer, 1024);
        printf("Received printer name: %s\n", buffer);

        // Find matching printer in printers array
        for (i = 0; i < MAX_PRINTERS; i++) {
            if (strcmp(printers[i].name, buffer) == 0) {
                break;
            }
        }

        // If printer found, send printer IP address and port number
        if (i != MAX_PRINTERS) {
            char *ip_addr = printers[i].ip_addr;
            int port = printers[i].port;
            send(client_sock, ip_addr, strlen(ip_addr), 0);
            send(client_sock, &port, sizeof(int), 0);
        } else {
            printf("Printer not found\n");
        }

        // Close connection
        close(client_sock);
    }

    return 0;
}