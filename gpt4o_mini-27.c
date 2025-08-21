//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define COMMAND "iwlist scanning"

void clear_screen() {
    // Clear the terminal screen
    printf("\033[H\033[J");
}

void display_networks(const char *output) {
    const char *network_start = "Cell ";
    const char *end_of_cell = "\n\n";
    
    char *pos = strstr((char *)output, network_start);
    if (!pos) {
        printf("No wireless networks found.\n");
        return;
    }

    printf("Found Wireless Networks:\n");
    while (pos) {
        char *end = strstr(pos, end_of_cell);
        if (!end) {
            end = pos + strlen(pos);
        }
        
        // Extract and print the network information
        printf("%.*s\n", (int)(end-pos), pos);
        
        // Move to next occurrence of the network start
        pos = strstr(end, network_start);
    }
}

char *execute_command(const char *command) {
    FILE *fp;
    char *output = malloc(BUFFER_SIZE);
    if (!output) {
        perror("Failed to allocate memory");
        exit(EXIT_FAILURE);
    }
    
    if ((fp = popen(command, "r")) == NULL) {
        perror("Failed to run command");
        free(output);
        exit(EXIT_FAILURE);
    }
    
    // Read the output a line at a time - output it.
    while (fgets(output, BUFFER_SIZE, fp) != NULL) {
        printf("%s", output);
    }

    // Close the process
    pclose(fp);
    return output;
}

int main() {
    clear_screen();
    printf("Wi-Fi Network Scanner\n");
    printf("----------------------\n");

    // Execute the iwlist command and capture output
    char *command_output = execute_command(COMMAND);
    
    // Display the networks from the output
    display_networks(command_output);
    
    free(command_output);
    return 0;
}