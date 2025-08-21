//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define MAX_PACKET_SIZE 1024
#define MAX_PROTOCOLS 10
#define MAX_IP_ADDRESS_LENGTH 16
#define MAX_PORT_LENGTH 6

typedef struct {
    char ip_address[MAX_IP_ADDRESS_LENGTH];
    char protocol[MAX_PROTOCOLS];
    char port[MAX_PORT_LENGTH];
    int packet_size;
    time_t timestamp;
} Packet;

void init_packet(Packet *packet) {
    strcpy(packet->protocol, "unknown");
    strcpy(packet->port, "unknown");
    packet->packet_size = 0;
    packet->timestamp = time(NULL);
}

bool is_valid_ip_address(char *ip_address) {
    char *dot_pos = strchr(ip_address, '.');
    if (dot_pos == NULL) {
        return false;
    }
    while (*dot_pos!= '\0') {
        dot_pos++;
        if (dot_pos == strchr(ip_address, '.') + 1) {
            return false;
        }
    }
    return true;
}

void print_packet(Packet *packet) {
    printf("IP Address: %s\n", packet->ip_address);
    printf("Protocol: %s\n", packet->protocol);
    printf("Port: %s\n", packet->port);
    printf("Packet Size: %d bytes\n", packet->packet_size);
    printf("Timestamp: %s\n", ctime(&packet->timestamp));
}

int main() {
    Packet packet;
    char input_buffer[MAX_PACKET_SIZE];
    int input_buffer_index = 0;

    init_packet(&packet);

    while (fgets(input_buffer, MAX_PACKET_SIZE, stdin)!= NULL) {
        input_buffer[strcspn(input_buffer, "\r\n")] = '\0';
        char *ip_address = strtok(input_buffer, " ");
        char *protocol = strtok(NULL, " ");
        char *port = strtok(NULL, " ");
        int packet_size = strlen(input_buffer);

        if (is_valid_ip_address(ip_address)) {
            strcpy(packet.ip_address, ip_address);
            strcpy(packet.protocol, protocol);
            strcpy(packet.port, port);
            packet.packet_size = packet_size;

            print_packet(&packet);
        } else {
            printf("Invalid IP address: %s\n", ip_address);
        }
    }

    return 0;
}