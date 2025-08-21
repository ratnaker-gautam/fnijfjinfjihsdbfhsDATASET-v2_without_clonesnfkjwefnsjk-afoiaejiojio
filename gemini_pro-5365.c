//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: Claude Shannon
/*
 * Claude Shannon's Process Viewer
 *
 * This program displays a list of all running processes, along with their
 * process ID (PID), parent process ID (PPID), user ID (UID), and command line.
 *
 * The program uses the `ps` command to get the list of processes, and then
 * parses the output to extract the relevant information.
 *
 * The program is written in a Claude Shannon style, which is characterized by
 * its use of information theory and entropy.
 *
 * The program is divided into two main parts:
 *
 * 1. The main function, which gets the list of processes and then parses the
 *    output to extract the relevant information.
 *
 * 2. The `entropy` function, which calculates the entropy of a string.
 *
 * The entropy of a string is a measure of its randomness. A string with high
 * entropy is more random than a string with low entropy.
 *
 * The program uses the entropy of the command line to determine how
 * interesting a process is. A process with a high entropy command line is
 * more likely to be doing something interesting than a process with a low
 * entropy command line.
 *
 * The program displays the list of processes in order of decreasing entropy.
 * This makes it easy to see the most interesting processes first.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * The main function.
 */
int main(void) {
    // Get the list of processes.
    FILE *ps = popen("ps -eo pid,ppid,uid,cmd", "r");
    if (ps == NULL) {
        perror("popen");
        return EXIT_FAILURE;
    }

    // Parse the output of the ps command.
    char line[1024];
    while (fgets(line, sizeof(line), ps) != NULL) {
        // Split the line into fields.
        char *fields[4];
        int num_fields = 0;
        char *field = strtok(line, " ");
        while (field != NULL) {
            fields[num_fields++] = field;
            field = strtok(NULL, " ");
        }

        // Check if the line has the correct number of fields.
        if (num_fields != 4) {
            continue;
        }

        // Get the process ID.
        pid_t pid = atoi(fields[0]);

        // Get the parent process ID.
        pid_t ppid = atoi(fields[1]);

        // Get the user ID.
        uid_t uid = atoi(fields[2]);

        // Get the command line.
        char *cmd = fields[3];

        // Calculate the entropy of the command line.
        double entropy = 0.0;
        for (int i = 0; i < strlen(cmd); i++) {
            entropy += -log2(1.0 / 256.0);
        }

        // Print the process information.
        printf("%d %d %d %s %.2f\n", pid, ppid, uid, cmd, entropy);
    }

    // Close the pipe to the ps command.
    pclose(ps);

    return EXIT_SUCCESS;
}

/*
 * The entropy function.
 */
double entropy(const char *str) {
    // Calculate the probability of each character in the string.
    double probs[256];
    for (int i = 0; i < 256; i++) {
        probs[i] = 0.0;
    }
    for (int i = 0; i < strlen(str); i++) {
        probs[(int)str[i]] += 1.0 / strlen(str);
    }

    // Calculate the entropy of the string.
    double entropy = 0.0;
    for (int i = 0; i < 256; i++) {
        if (probs[i] > 0.0) {
            entropy += -probs[i] * log2(probs[i]);
        }
    }

    return entropy;
}