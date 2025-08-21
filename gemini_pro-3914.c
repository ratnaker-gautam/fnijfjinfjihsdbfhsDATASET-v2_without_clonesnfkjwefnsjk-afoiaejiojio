//GEMINI-pro DATASET v1.0 Category: Packet Capturer with pcap library ; Style: scientific
#include <pcap.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

/*
 * This function is the callback function that is called by pcap_loop() for each
 * packet that is captured.  It is passed the user data that was specified in the
 * call to pcap_loop(), the packet header, and the packet data.
 */
void packet_handler(u_char *user, const struct pcap_pkthdr *header, const u_char *data)
{
    struct in_addr *addr;
    printf("Packet length: %d\n", header->len);
    printf("Packet data:\n");
    for (int i = 0; i < header->len; i++) {
        printf("%02x ", data[i]);
        if (i % 16 == 15) {
            printf("\n");
        }
    }
    printf("\n");

    /* Determine the IP addresses of the source and destination hosts. */
    addr = (struct in_addr *) &data[16];
    printf("Source IP address: %s\n", inet_ntoa(*addr));
    addr = (struct in_addr *) &data[20];
    printf("Destination IP address: %s\n", inet_ntoa(*addr));

    /* Print the port numbers of the source and destination hosts. */
    printf("Source port: %d\n", ntohs(*(short *) &data[34]));
    printf("Destination port: %d\n", ntohs(*(short *) &data[36]));

    /* Print the protocol number. */
    printf("Protocol: %d\n", data[23]);

    /* Print the data portion of the packet. */
    printf("Data:\n");
    for (int i = 0; i < header->len - 40; i++) {
        printf("%02x ", data[i + 40]);
        if (i % 16 == 15) {
            printf("\n");
        }
    }
    printf("\n");
}

int main(int argc, char *argv[])
{
    char *device;
    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle;
    struct bpf_program fp;
    char filter_exp[] = "tcp and port 80";

    /* Get the name of the network device to capture packets from. */
    device = pcap_lookupdev(errbuf);
    if (device == NULL) {
        fprintf(stderr, "Error: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    /* Open the network device for packet capture. */
    handle = pcap_open_live(device, BUFSIZ, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "Error: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    /* Compile the filter expression. */
    if (pcap_compile(handle, &fp, filter_exp, 0, 0) == -1) {
        fprintf(stderr, "Error: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    /* Set the filter expression. */
    if (pcap_setfilter(handle, &fp) == -1) {
        fprintf(stderr, "Error: %s\n", pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    /* Start capturing packets. */
    pcap_loop(handle, -1, packet_handler, NULL);

    /* Close the network device. */
    pcap_close(handle);

    return EXIT_SUCCESS;
}