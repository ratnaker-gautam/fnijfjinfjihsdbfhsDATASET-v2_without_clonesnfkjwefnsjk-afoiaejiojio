//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: random
#include <stdio.h>
#include <stdlib.h>

//some random string to clear the screen
#define CLEAR_SCREEN  "\e[1;1H\e[2J"

//function to scan for wireless networks
int scan_networks(void) {

    //your platform may require different commands, adjust as needed
    system("iwlist scan > scan_results.txt");
    return 0;
}

//function to parse scan results and print network information
int parse_results(void) {
    FILE *fp;
    int i = 0;
    char line[256];

    //open scan results file
    fp = fopen("scan_results.txt", "r");
    if (fp == NULL) {
        printf("Error opening scan results file.\n");
        return -1;
    }

    //parse results and print network information
    while (fgets(line, sizeof(line), fp)) {

        //SSID
        if (strstr(line, "ESSID:")) {
            printf("Network %d: %s", i + 1, line + strlen("ESSID:"));
        }

        //BSSID
        if (strstr(line, "Address:")) {
            printf("BSSID: %s", line + strlen("Address:"));
        }

        //Channel
        if (strstr(line, "Channel:")) {
            printf("Channel: %s", line + strlen("Channel:"));
        }

        //Signal level
        if (strstr(line, "Signal level:")) {
            printf("Signal level: %s", line + strlen("Signal level:"));
        }

        //Encryption
        if (strstr(line, "Encryption key:")) {
            printf("Encryption: %s", line + strlen("Encryption key:"));
        }

        printf("\n");
        i++;
    }

    //close scan results file
    fclose(fp);
    return 0;
}

int main(void) {

    //clear screen
    printf(CLEAR_SCREEN);

    //scan for networks
    scan_networks();

    //parse results and print network information
    parse_results();

    return 0;
}