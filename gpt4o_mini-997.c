//GPT-4o-mini DATASET v1.0 Category: Port Scanner ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define MAX_CONN 1024

void unveil_ports(const char *ip_to_inspect) {
    int sock_fd, probe;
    struct sockaddr_in connection;
    char elusive_ports[MAX_CONN];
    
    printf("Commencing the grand examination of IP: %s\n", ip_to_inspect);
    
    for (probe = 1; probe < 1024; probe++) {
        sock_fd = socket(AF_INET, SOCK_STREAM, 0);
        if (sock_fd < 0) {
            perror("Enigma failed to open socket!");
            exit(EXIT_FAILURE);
        }

        connection.sin_family = AF_INET;
        connection.sin_port = htons(probe);
        connection.sin_addr.s_addr = inet_addr(ip_to_inspect);
        
        int ready_check = connect(sock_fd, (struct sockaddr*)&connection, sizeof(connection));
        
        if (ready_check == 0) {
            printf("Port %d: Open - A secret door is ajar!\n", probe);
            elusive_ports[probe] = 1;
        } else {
            elusive_ports[probe] = 0;
        }
        
        close(sock_fd);
        usleep(1000); // A pause to ensure we don't raise alarms
    }
    
    printf("\nAnalysis completed. Here's the secretive tapestry:\n");
    for (int i = 1; i < 1024; i++) {
        if (elusive_ports[i]) {
            printf("A whisper from port %d: It stands open!\n", i);
        }
    }
    
    printf("End of cipher.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: ./portscanner <IP_ADDRESS>\n");
        return EXIT_FAILURE;
    }
    
    unveil_ports(argv[1]);
    
    return EXIT_SUCCESS;
}