//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <netinet/ip_icmp.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#define MAX_PACKET_SIZE 65536
#define SNAPLEN 1500

struct packet {
    u_char *data;
    int len;
};

pcap_t *pcap_handle;
char errbuf[PCAP_ERRBUF_SIZE];

void process_packet(u_char *args, const struct pcap_pkthdr *header, const u_char *packet) {
    struct packet *pkt = (struct packet *) args;

    pkt->data = (u_char *) malloc(header->caplen);
    memcpy(pkt->data, packet, header->caplen);
    pkt->len = header->caplen;
}

int main(int argc, char *argv[]) {
    char *dev = "eth0";
    char filter_exp[] = "tcp or udp";
    bpf_u_int32 mask;
    bpf_u_int32 net;
    struct bpf_program fp;
    char *pcap_err;
    int i, j, k, n, m;
    int tcp_flag = 0, udp_flag = 0;
    int tcp_cnt = 0, udp_cnt = 0;
    int tcp_syn = 0, tcp_ack = 0, tcp_fin = 0;
    struct in_addr src_ip, dst_ip;
    u_short src_port, dst_port;
    struct timeval tv;
    struct tm *tm;
    char timestamp[80];

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <pcap_file>\n", argv[0]);
        exit(1);
    }

    pcap_handle = pcap_open_offline(argv[1], errbuf);
    if (pcap_handle == NULL) {
        fprintf(stderr, "Error opening pcap file: %s\n", errbuf);
        exit(1);
    }

    if (pcap_compile(pcap_handle, &fp, filter_exp, 1, 0)!= 0) {
        fprintf(stderr, "Error compiling filter expression: %s\n", pcap_geterr(pcap_handle));
        exit(1);
    }

    if (pcap_setfilter(pcap_handle, &fp)!= 0) {
        fprintf(stderr, "Error setting filter: %s\n", pcap_geterr(pcap_handle));
        exit(1);
    }

    if (pcap_loop(pcap_handle, -1, process_packet, NULL) < 0) {
        fprintf(stderr, "Error capturing packets: %s\n", pcap_geterr(pcap_handle));
        exit(1);
    }

    pcap_close(pcap_handle);

    printf("Total packets captured: %d\n", tcp_cnt + udp_cnt);
    printf("TCP packets: %d\n", tcp_cnt);
    printf("UDP packets: %d\n", udp_cnt);
    printf("TCP SYN packets: %d\n", tcp_syn);
    printf("TCP ACK packets: %d\n", tcp_ack);
    printf("TCP FIN packets: %d\n", tcp_fin);

    return 0;
}