//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: modular
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

/* Callback function to process each packet */
void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    printf("Received a packet with length of [%d] bytes\n", header->len);
    printf("Packet data: ");
    for (int i = 0; i < header->len; i++) {
        printf("%02x ", packet[i]);
    }
    printf("\n\n");
}

int main(int argc, char *argv[]) {
    char *device;
    char errbuf[PCAP_ERRBUF_SIZE];

    /* Find a suitable device to capture packets from */
    device = pcap_lookupdev(errbuf);
    if (device == NULL) {
        fprintf(stderr, "Error finding a suitable device: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    /* Open the device for capturing packets */
    pcap_t *handle = pcap_open_live(device, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error opening the device: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    /* Set the filter for capturing packets */
    struct bpf_program filter;
    if (pcap_compile(handle, &filter, "tcp port 80", 1, 0) == -1) {
        fprintf(stderr, "Error compiling the filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    /* Set the filter to the handle */
    if (pcap_setfilter(handle, &filter) == -1) {
        fprintf(stderr, "Error setting the filter: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    /* Start capturing packets */
    if (pcap_loop(handle, -1, packet_handler, NULL) == -1) {
        fprintf(stderr, "Error capturing packets: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    /* Close the device */
    pcap_close(handle);

    return EXIT_SUCCESS;
}