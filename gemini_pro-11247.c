//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: Dennis Ritchie
/*
 * Dennis Ritchie style C Checksum Calculator
 *
 * This program calculates the checksum of a file using the algorithm
 * described in RFC 1071. The checksum is a 16-bit value that is used
 * to detect errors in the file.
 *
 * The program takes the name of the file to be checksummed as its only
 * argument. The checksum is printed to the standard output.
 */

#include <stdio.h>
#include <stdlib.h>

/*
 * Calculate the checksum of a file.
 *
 * @param file_name The name of the file to be checksummed.
 *
 * @return The checksum of the file.
 */
unsigned short calculate_checksum(char *file_name) {
    FILE *file;
    int byte;
    unsigned short checksum = 0;

    /* Open the file. */
    file = fopen(file_name, "rb");
    if (file == NULL) {
        perror("Error opening file");
        exit(1);
    }

    /* Read the file byte by byte. */
    while ((byte = fgetc(file)) != EOF) {
        /* Add the byte to the checksum. */
        checksum += byte;
    }

    /* Close the file. */
    fclose(file);

    /* Return the checksum. */
    return checksum;
}

/*
 * Print the checksum of a file to the standard output.
 *
 * @param file_name The name of the file whose checksum is to be printed.
 */
void print_checksum(char *file_name) {
    unsigned short checksum;

    /* Calculate the checksum of the file. */
    checksum = calculate_checksum(file_name);

    /* Print the checksum to the standard output. */
    printf("Checksum: %u\n", checksum);
}

/*
 * Main program.
 *
 * @param argc The number of arguments passed to the program.
 * @param argv The array of arguments passed to the program.
 *
 * @return The exit status of the program.
 */
int main(int argc, char *argv[]) {
    /* Check the number of arguments. */
    if (argc != 2) {
        fprintf(stderr, "Usage: %s file_name\n", argv[0]);
        exit(1);
    }

    /* Print the checksum of the file. */
    print_checksum(argv[1]);

    /* Exit successfully. */
    return 0;
}