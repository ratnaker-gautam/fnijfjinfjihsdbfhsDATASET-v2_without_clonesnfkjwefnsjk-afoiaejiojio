//Falcon-180B DATASET v1.0 Category: Checksum Calculator ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000

int calculate_checksum(char* line) {
    int sum = 0;
    int i;

    for (i = 0; line[i]!= '\0'; i++) {
        sum += tolower(line[i]);
    }

    return sum;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    int line_number = 1;
    int checksum = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        int line_checksum = calculate_checksum(line);
        checksum += line_checksum;

        printf("Line %d checksum: %d\n", line_number, line_checksum);

        line_number++;
    }

    printf("Total checksum: %d\n", checksum);

    fclose(file);

    return 0;
}