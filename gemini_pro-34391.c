//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: careful
/*
 * Wi-Fi Signal Strength Analyzer
 *
 * This program scans for available Wi-Fi networks and displays their signal strengths.
 * It uses the iwlist command to retrieve the signal strength information.
 *
 * The program is written in C and requires the following libraries:
 *
 * - iwlist
 * - stdio
 * - string.h
 *
 * To compile the program, use the following command:
 *
 * gcc -o wifi_signal_strength_analyzer wifi_signal_strength_analyzer.c
 *
 * To run the program, use the following command:
 *
 * ./wifi_signal_strength_analyzer
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

int main()
{
    // Get the output of the iwlist scan command
    FILE *iwlist = popen("iwlist wlan0 scan", "r");
    if (iwlist == NULL)
    {
        perror("popen");
        return EXIT_FAILURE;
    }

    // Read the output of the iwlist scan command
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, iwlist) != NULL)
    {
        // Parse the output of the iwlist scan command
        char *ssid = strtok(line, ":");
        char *signal_strength = strtok(NULL, ":");

        // Print the SSID and signal strength
        printf("%s: %s\n", ssid, signal_strength);
    }

    // Close the iwlist scan command
    pclose(iwlist);

    return EXIT_SUCCESS;
}