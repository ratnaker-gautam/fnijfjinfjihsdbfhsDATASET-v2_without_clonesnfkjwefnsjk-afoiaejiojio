//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: Claude Shannon
/*
 * Shannon's Wi-Fi Signal Strength Analyzer
 *
 * This program measures the strength of Wi-Fi signals and displays the results in a graphical format.
 * The program uses the iwlist command to collect the signal strength data and then parses the output to extract the relevant information.
 * The program then uses the gnuplot command to generate a graph of the signal strength data.
 *
 * The program is named after Claude Shannon, who is considered the father of information theory.
 * Shannon's work on information theory laid the foundation for the development of modern communication systems, including Wi-Fi.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
    // Check the command line arguments.

    if (argc != 2)
    {
        fprintf(stderr, "Usage: %s <interface>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Get the interface name from the command line arguments.

    char *interface = argv[1];

    // Create a command to collect the signal strength data.

    char command[1024];
    snprintf(command, sizeof(command), "iwlist %s scan | grep -A 10 'Signal level:'", interface);

    // Execute the command and store the output in a string.

    FILE *fp = popen(command, "r");
    if (fp == NULL)
    {
        perror("popen");
        return EXIT_FAILURE;
    }

    char output[1024];
    size_t output_size = fread(output, 1, sizeof(output), fp);
    if (output_size == 0)
    {
        fprintf(stderr, "fread: no data\n");
        return EXIT_FAILURE;
    }

    // Close the pipe.

    pclose(fp);

    // Parse the output to extract the signal strength data.

    int i = 0;
    int signal_strength[100];
    char *line = strtok(output, "\n");
    while (line != NULL)
    {
        if (i >= 100)
        {
            fprintf(stderr, "Too many signal strength values\n");
            return EXIT_FAILURE;
        }

        char *value = strchr(line, ':');
        if (value == NULL)
        {
            fprintf(stderr, "Invalid signal strength value: %s\n", line);
            return EXIT_FAILURE;
        }

        signal_strength[i] = atoi(value + 1);
        i++;

        line = strtok(NULL, "\n");
    }

    // Create a gnuplot script to generate the graph.

    FILE *gp = popen("gnuplot", "w");
    if (gp == NULL)
    {
        perror("popen");
        return EXIT_FAILURE;
    }

    fprintf(gp, "set title \"Wi-Fi Signal Strength\"\n");
    fprintf(gp, "set xlabel \"Time (s)\"\n");
    fprintf(gp, "set ylabel \"Signal Strength (dBm)\"\n");
    fprintf(gp, "plot '-' with lines title \"%s\"\n", interface);

    // Write the signal strength data to the gnuplot script.

    for (i = 0; i < 100; i++)
    {
        fprintf(gp, "%d %d\n", i, signal_strength[i]);
    }

    // Close the gnuplot script.

    fprintf(gp, "e\n");
    pclose(gp);

    return EXIT_SUCCESS;
}