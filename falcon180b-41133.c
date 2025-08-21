//Falcon-180B DATASET v1.0 Category: Temperature Converter ; Style: mind-bending
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_LINE_NUMBERS 1000

char* lines[MAX_LINE_NUMBERS];
int num_lines = 0;

void read_file(FILE* file) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        lines[num_lines] = strdup(line);
        num_lines++;
    }
}

void write_file(FILE* file) {
    for (int i = 0; i < num_lines; i++) {
        fprintf(file, "%s\n", lines[i]);
    }
}

void convert_temperature(char* line, int* converted) {
    char* endptr;
    double temperature = strtod(line, &endptr);
    if (*endptr == 'F') {
        *converted = (int) (temperature - 32) * 5 / 9;
    } else if (*endptr == 'C') {
        *converted = (int) (temperature * 9 / 5) + 32;
    } else {
        printf("Invalid temperature unit\n");
        *converted = 0;
    }
}

int main() {
    FILE* input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file\n");
        return 1;
    }
    read_file(input_file);
    fclose(input_file);

    FILE* output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error opening output file\n");
        return 1;
    }

    for (int i = 0; i < num_lines; i++) {
        int converted_temperature = 0;
        if (strstr(lines[i], "F")!= NULL) {
            convert_temperature(lines[i], &converted_temperature);
            fprintf(output_file, "%.2fF = %.2fC\n", converted_temperature + 32, converted_temperature);
        } else if (strstr(lines[i], "C")!= NULL) {
            convert_temperature(lines[i], &converted_temperature);
            fprintf(output_file, "%.2fC = %.2fF\n", converted_temperature, converted_temperature * 9 / 5 + 32);
        }
    }

    fclose(output_file);
    return 0;
}