//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netinet/tcp.h>

#define PORT 8080

#define OK 0
#define ERROR 1
#define ACK 2
#define SYN 3
#define SYN_ACK 4
#define RST 5
#define FIN 6
#define PSH 7
#define ACK_PSH 8
#define FIN_ACK 9

struct packet_header {
    int version;
    int header_length;
    int source_port;
    int destination_port;
    int sequence_number;
    int acknowledgement;
    int data_offset;
    int reserved;
    int flags;
    int window_size;
    int checksum;
    int urgent_pointer;
};

int main() {
    int socket_fd, client_socket_fd, status, client_status;
    struct sockaddr_in server_address, client_address;
    struct packet_header packet_header;
    char buffer[1024];

    if ((socket_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("ERROR opening socket");
        return ERROR;
    }

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    if (bind(socket_fd, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("ERROR on binding");
        return ERROR;
    }

    if (listen(socket_fd, 5) == -1) {
        perror("ERROR on listening");
        return ERROR;
    }

    if ((client_socket_fd = accept(socket_fd, (struct sockaddr *)&client_address, &client_status)) == -1) {
        perror("ERROR on accepting");
        return ERROR;
    }

    printf("Connected to client (%s:%d)\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));

    // Read data from client
    while (read(client_socket_fd, &packet_header, sizeof(packet_header)) == sizeof(packet_header)) {
        switch (packet_header.flags) {
            case SYN:
                printf("Received SYN from %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));
                send(client_socket_fd, "ACK", strlen("ACK"), 0);
                break;
            case SYN_ACK:
                printf("Received SYN-ACK from %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));
                send(client_socket_fd, "ACK", strlen("ACK"), 0);
                break;
            case RST:
                printf("Received RST from %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));
                send(client_socket_fd, "RST", strlen("RST"), 0);
                break;
            case FIN:
                printf("Received FIN from %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));
                send(client_socket_fd, "ACK", strlen("ACK"), 0);
                break;
            case ACK:
                printf("Received ACK from %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));
                send(client_socket_fd, "ACK", strlen("ACK"), 0);
                break;
            default:
                printf("Received unknown flag from %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));
                send(client_socket_fd, "RST", strlen("RST"), 0);
        }
    }

    close(client_socket_fd);
    return OK;
}