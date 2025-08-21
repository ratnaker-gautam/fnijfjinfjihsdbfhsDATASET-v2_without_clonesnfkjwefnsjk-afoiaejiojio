//MISTRAL-7B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: genius
#include <stdio.h>
#include <pcap.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PACKET_LENGTH 1514
#define KEYWORD_LENGTH 7

typedef struct {
    u_char packet[PACKET_LENGTH];
    char keyword[KEYWORD_LENGTH];
} packet_t;

void handle_packet(const u_char *packet, const struct pcap_pkthdr *header, const u_int8_t *user);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s interface\n", argv[0]);
        return 1;
    }

    pcap_t *handle;
    char errbuf[PCAP_ERRBUF_SIZE];

    handle = pcap_open_live(argv[1], PACKET_LENGTH, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening device: %s\n", errbuf);
        return 1;
    }

    pcap_loop(handle, -1, handle_packet, NULL);

    pcap_close(handle);

    return 0;
}

void handle_packet(const u_char *packet, const struct pcap_pkthdr *header, const u_int8_t *user) {
    packet_t *packet_data = (packet_t *) malloc(sizeof(packet_t));

    memcpy(packet_data->packet, packet, header->len);
    packet_data->packet[header->len] = '\0';

    int i;
    for (i = 0; i < header->len; i++) {
        if (packet_data->packet[i] == 'g' && packet_data->packet[i+1] == 'e' && packet_data->packet[i+2] == 'n' && packet_data->packet[i+3] == 'i' && packet_data->packet[i+4] == 'u' && packet_data->packet[i+5] == 's' && packet_data->packet[i+6] == ' ') {
            strncpy(packet_data->keyword, packet_data->packet + i, KEYWORD_LENGTH);
            break;
        }
    }

    printf("Packet captured: %s\n", packet_data->packet);
    printf("Keyword found: %s\n", packet_data->keyword);

    free(packet_data);
}