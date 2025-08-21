//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <pcap.h>
#include <netinet/in.h>

struct radiotap_header {
    u_int8_t      it_version;         /* set to 0 */
    u_int8_t      it_pad;             /* set to 0 */
    u_int16_t     it_len;             /* entire length */
    u_int32_t     it_present;         /* fields present */
    u_int8_t      it_rate;            /* 1e6 times actual rate in bps */
    u_int8_t      it_channel;         /* 1=1MHz, 2=2MHz, etc */
    u_int16_t     it_fhss;            /* FHSS parameters */
    u_int16_t     it_dbm_antsignal;   /* dBm, antenna signal strength */
    u_int16_t     it_dbm_antnoise;    /* dBm, antenna noise strength */
    u_int32_t     it_lock_quality;    /* lock quality */
    u_int8_t      it_rx_flags;        /* RX flags */
    u_int8_t      it_tx_flags;        /* TX flags */
    u_int16_t     it_data_retries;    /* number of data retries */
    u_int32_t     it_chan_freq;       /* channel frequency (2.4GHz band units) */
    u_int32_t     it_timestamp_lo;    /* timestamp, low 32 bits */
    u_int32_t     it_timestamp_hi;    /* timestamp, high 32 bits */
    u_int16_t     it_ant_signal;     /* antenna signal strength dB */
    u_int16_t     it_ant_noise;      /* antenna noise strength dB */
} __attribute__((packed));

static void print_radiotap_header(pcap_t *handle, const u_char *packet) {
    const struct radiotap_header *rh = (const struct radiotap_header *)packet;

    printf("Radiotap header:\n");
    printf("  Version: %u\n", rh->it_version);
    printf("  Length: %u\n", rh->it_len);
    printf("  Present flags: 0x%08x\n", rh->it_present);

    if (rh->it_present & (1 << 0)) {
        printf("  Rate: %.1f Mbit/s\n", rh->it_rate / 2.0);
    }

    if (rh->it_present & (1 << 1)) {
        printf("  Channel: %u\n", rh->it_channel);
    }

    if (rh->it_present & (1 << 2)) {
        printf("  FHSS: 0x%04x\n", rh->it_fhss);
    }

    if (rh->it_present & (1 << 3)) {
        printf("  Antenna signal strength: %d dBm\n", rh->it_dbm_antsignal);
    }

    if (rh->it_present & (1 << 4)) {
        printf("  Antenna noise strength: %d dBm\n", rh->it_dbm_antnoise);
    }

    if (rh->it_present & (1 << 5)) {
        printf("  Lock quality: %u\n", rh->it_lock_quality);
    }

    if (rh->it_present & (1 << 6)) {
        printf("  RX flags: 0x%02x\n", rh->it_rx_flags);
    }

    if (rh->it_present & (1 << 7)) {
        printf("  TX flags: 0x%02x\n", rh->it_tx_flags);
    }

    if (rh->it_present & (1 << 8)) {
        printf("  Data retries: %u\n", rh->it_data_retries);
    }

    if (rh->it_present & (1 << 9)) {
        printf("  Channel frequency: %.3f GHz\n", rh->it_chan_freq / 1000.0);
    }

    if (rh->it_present & (1 << 10)) {
        printf("  Timestamp: %u.%06u sec\n", rh->it_timestamp_hi, rh->it_timestamp_lo);
    }

    if (rh->it_present & (1 << 11)) {
        printf("  Antenna signal strength: %d dB\n", rh->it_ant_signal);
    }

    if (rh->it_present & (1 << 12)) {
        printf("  Antenna noise strength: %d dB\n", rh->it_ant_noise);
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char errbuf[PCAP_ERRBUF_SIZE];
    pcap_t *handle = pcap_open_live(argv[1], 65535, 1, 1000, errbuf);
    if (handle == NULL) {
        fprintf(stderr, "pcap_open_live: %s\n", errbuf);
        return EXIT_FAILURE;
    }

    while (1) {
        struct pcap_pkthdr *header;
        const u_char *packet;
        int res = pcap_next_ex(handle, &header, &packet);
        if (res == 0) continue;
        if (res == -1) {
            fprintf(stderr, "pcap_next_ex: %s\n", pcap_geterr(handle));
            break;
        }

        if (header->len < sizeof(struct radiotap_header)) continue;

        print_radiotap_header(handle, packet);
    }

    pcap_close(handle);

    return EXIT_SUCCESS;
}