//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000

/*
 * Function to calculate the checksum of a line
 *
 * @param line The line to calculate the checksum for
 * @return The checksum as an unsigned integer
 */
unsigned int calculate_checksum(char *line) {
    unsigned int checksum = 0;
    int i = 0;

    // Loop through each character in the line
    while (line[i]!= '\0') {
        // Convert the character to uppercase
        line[i] = toupper(line[i]);
        // Add the ASCII value of the character to the checksum
        checksum += (unsigned int) line[i];
        i++;
    }

    return checksum;
}

/*
 * Function to read a line from the user and calculate its checksum
 *
 * @param None
 * @return None
 */
void read_line_and_calculate_checksum() {
    char line[MAX_LINE_LENGTH];
    printf("Enter a line: ");
    fgets(line, MAX_LINE_LENGTH, stdin);
    // Remove the newline character from the end of the line
    line[strcspn(line, "\n")] = '\0';
    // Calculate the checksum of the line
    unsigned int checksum = calculate_checksum(line);
    // Print the line and its checksum
    printf("Line: %s\nChecksum: %u\n", line, checksum);
}

int main() {
    read_line_and_calculate_checksum();
    return 0;
}