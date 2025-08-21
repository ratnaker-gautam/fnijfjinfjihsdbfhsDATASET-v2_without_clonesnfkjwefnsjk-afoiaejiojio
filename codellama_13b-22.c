//Code Llama-13B DATASET v1.0 Category: Packet Capturer with pcap library ; Style: secure
/*
 * packet_capturer.c
 *
 * A simple packet capturer using the pcap library.
 *
 * Compile with:
 * $ gcc -o packet_capturer packet_capturer.c -lpcap
 *
 * Usage:
 * $ ./packet_capturer [interface] [output_file]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>

#define MAX_PACKET_SIZE 1518

void packet_handler(u_char *args, const struct pcap_pkthdr *header, const u_char *packet)
{
    FILE *output_file = (FILE *)args;
    fwrite(packet, 1, header->len, output_file);
}

int main(int argc, char *argv[])
{
    char *interface;
    char *output_file;
    pcap_t *pcap_handle;
    char pcap_errbuf[PCAP_ERRBUF_SIZE];

    if (argc != 3) {
        printf("Usage: %s <interface> <output_file>\n", argv[0]);
        return 1;
    }

    interface = argv[1];
    output_file = argv[2];

    pcap_handle = pcap_open_live(interface, BUFSIZ, 1, 1000, pcap_errbuf);
    if (pcap_handle == NULL) {
        fprintf(stderr, "Could not open interface %s: %s\n", interface, pcap_errbuf);
        return 1;
    }

    FILE *output_fp = fopen(output_file, "w");
    if (output_fp == NULL) {
        fprintf(stderr, "Could not open output file %s\n", output_file);
        return 1;
    }

    pcap_loop(pcap_handle, -1, packet_handler, (u_char *)output_fp);

    fclose(output_fp);
    pcap_close(pcap_handle);

    return 0;
}