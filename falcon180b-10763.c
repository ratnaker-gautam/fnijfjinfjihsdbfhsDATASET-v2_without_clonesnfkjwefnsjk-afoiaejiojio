//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define TRUE 1
#define FALSE 0
#define MAX_DATA_SIZE 1024

// Function to get the signal strength
int getSignalStrength(char *ssid) {
    FILE *fp;
    char cmd[50] = "sudo iwlist wlan0 scan | grep ";
    strcat(cmd, ssid);
    strcat(cmd, " | grep Signal level");
    fp = popen(cmd, "r");
    if (fp == NULL) {
        printf("Error: Failed to execute command!\n");
        return FALSE;
    }
    char line[MAX_DATA_SIZE];
    fgets(line, MAX_DATA_SIZE, fp);
    pclose(fp);
    int pos = strlen(line) - 1;
    while (line[pos]!= ':') {
        pos--;
    }
    pos++;
    char strength[10];
    strncpy(strength, &line[pos], 10);
    int signal = atoi(strength);
    return signal;
}

// Function to get the list of available Wi-Fi networks
void getWiFiList() {
    FILE *fp;
    char cmd[50] = "sudo iwlist wlan0 scan";
    fp = popen(cmd, "r");
    if (fp == NULL) {
        printf("Error: Failed to execute command!\n");
        return;
    }
    char line[MAX_DATA_SIZE];
    while (fgets(line, MAX_DATA_SIZE, fp)!= NULL) {
        printf("%s", line);
    }
    pclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage:./program ssid\n");
        return FALSE;
    }
    char *ssid = argv[1];
    int signal = getSignalStrength(ssid);
    if (signal == FALSE) {
        return FALSE;
    }
    printf("The signal strength of %s is %d\n", ssid, signal);
    getWiFiList();
    return TRUE;
}