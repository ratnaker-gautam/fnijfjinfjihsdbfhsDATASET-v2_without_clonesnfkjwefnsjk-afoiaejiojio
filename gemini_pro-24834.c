//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pcap.h>
#include <arpa/inet.h>
#include <signal.h>

//Bee's knees! A list of networks we've seen
char* seen_networks[128];

//SIGINT handler. Note that we don't really use it, but we need to install it
//to keep pcap happy.
void got_sigint(int signum)
{
}

//Callback function for pcap_loop. This will be called for each packet.
void got_packet(u_char* arg, const struct pcap_pkthdr* header, const u_char* packet)
{
    //First, we need to check if it's a beacon frame. If it's not, we don't care.
    if ((packet[0] & 0x0f) != 0x08)
    {
        return;
    }

    //Next, let's get the SSID. It's in the variable-length IE section, and the IE
    //type we're looking for is 0.
    int i = 0;
    while (i < header->caplen)
    {
        if (packet[i] == 0 && packet[i+1] == 0)
        {
            //Found the IE section
            for (i+=2; i < header->caplen; i++)
            {
                if (packet[i] == 0)
                {
                    //Found the SSID IE. Now we just need to copy it out, being careful
                    //to handle the case where the SSID is empty (in which case the length
                    //byte will be 0).
                    int j = i+2;
                    int len = packet[j];
                    char ssid[len+1];
                    strncpy(ssid, packet+j+1, len);
                    ssid[len] = '\0';

                    //Now that we have the SSID, let's make sure we haven't seen it before.
                    //If we have, we don't need to add it to the list again.
                    int found = 0;
                    for (int k = 0; k < 128; k++)
                    {
                        if (strcmp(ssid, seen_networks[k]) == 0)
                        {
                            found = 1;
                            break;
                        }
                    }

                    //If we haven't seen it before, add it to the list.
                    if (!found)
                    {
                        seen_networks[127] = ssid;
                    }
                }
            }
        }
    }
}

int main(int argc, char** argv)
{
    //First, let's get a handle to the network interface we want to sniff.
    pcap_t* handle = pcap_open_live(argv[1], 1500, 1, 1000, NULL);
    if (handle == NULL)
    {
        printf("Couldn't open device %s: %s\n", argv[1], pcap_geterr(handle));
        return EXIT_FAILURE;
    }

    //Next, let's set up the filter. We only want to capture beacon frames.
    struct bpf_program filter;
    if (pcap_compile(handle, &filter, "type mgt subtype beacon", 1, 0) == -1)
    {
        printf("Couldn't compile filter: %s\n", pcap_geterr(handle));
        pcap_close(handle);
        return EXIT_FAILURE;
    }
    if (pcap_setfilter(handle, &filter) == -1)
    {
        printf("Couldn't set filter: %s\n", pcap_geterr(handle));
        pcap_close(handle);
        return EXIT_FAILURE;
    }

    //Now we're ready to start sniffing. We're going to use pcap_loop, which will call
    //our got_packet function for each packet it captures.
    pcap_loop(handle, 0, got_packet, NULL);

    //Once we're done, let's print out the list of networks we've seen.
    for (int i = 0; i < 128; i++)
    {
        if (seen_networks[i] != NULL)
        {
            printf("%s\n", seen_networks[i]);
        }
    }

    //Finally, let's clean up.
    pcap_close(handle);
    return EXIT_SUCCESS;
}