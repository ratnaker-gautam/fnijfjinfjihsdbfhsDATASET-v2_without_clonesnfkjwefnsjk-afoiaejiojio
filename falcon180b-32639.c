//Falcon-180B DATASET v1.0 Category: Network Packet Monitoring ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define TRUE 1
#define FALSE 0
#define MAX_SIZE 65535
#define PORT "8080"

typedef struct packet
{
    char data[MAX_SIZE];
    int size;
} PACKET;

void process_packet(PACKET *packet)
{
    printf("Packet received: %s\n", packet->data);
}

int main(int argc, char *argv[])
{
    int sock = 0;
    struct sockaddr_in server_addr;
    int opt = TRUE;
    char buffer[MAX_SIZE];

    if ((sock = socket(AF_INET, SOCK_RAW, IPPROTO_TCP)) == -1)
    {
        printf("Error creating socket\n");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)))
    {
        printf("Error setting socket option\n");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(PORT));
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        printf("Error binding socket\n");
        exit(EXIT_FAILURE);
    }

    while (TRUE)
    {
        memset(buffer, 0, MAX_SIZE);
        int bytes_received = recv(sock, buffer, MAX_SIZE, 0);

        if (bytes_received <= 0)
        {
            printf("Error receiving packet\n");
            exit(EXIT_FAILURE);
        }

        PACKET packet;
        packet.size = bytes_received;
        strncpy(packet.data, buffer, packet.size);
        process_packet(&packet);
    }

    close(sock);
    return 0;
}