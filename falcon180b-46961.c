//Falcon-180B DATASET v1.0 Category: Temperature Converter ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LEN 1000

int main() {
    char line[MAX_LINE_LEN];
    float temperature;
    char unit[5] = "";
    int valid_input = 0;

    while (1) {
        printf("Enter temperature (e.g. 25C or 77F): ");
        fgets(line, MAX_LINE_LEN, stdin);

        // Remove newline character
        line[strcspn(line, "\n")] = '\0';

        // Check if input is valid
        if (strlen(line) == 0 || strcmp(line, "quit") == 0) {
            break;
        }

        char *temp_str = strtok(line, " ");
        if (temp_str == NULL) {
            printf("Invalid input\n");
            continue;
        }

        temperature = atof(temp_str);
        if (temperature <= 0) {
            printf("Invalid temperature\n");
            continue;
        }

        char *unit_str = strtok(NULL, " ");
        if (unit_str == NULL) {
            printf("Invalid input\n");
            continue;
        }

        strcpy(unit, unit_str);

        // Check if unit is valid
        if (strcmp(unit, "C")!= 0 && strcmp(unit, "F")!= 0) {
            printf("Invalid unit\n");
            continue;
        }

        valid_input = 1;
    }

    return 0;
}