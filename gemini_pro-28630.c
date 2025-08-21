//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>

#define INPUT_BUFFER_SIZE 1024
#define MAX_FIELD_WIDTH 100
#define MAX_FIELDS 10

char *fields_with_default[MAX_FIELDS] = {
    "principal", "90000",
    "rate",      "5",
    "years",     "30",
    NULL,        NULL,
};

int get_trimmed_line(char *buffer, int size, char *prompt) {
    int i;

    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) {
        return -1;
    }

    i = strlen(buffer) - 1;
    while (isspace(buffer[i])) {
        buffer[i--] = '\0';
    }

    return 0;
}

int set_field(char *fields[][MAX_FIELD_WIDTH], char *field, char *value) {
    int i;

    for (i = 0; fields[i][0] != NULL; i++) {
        if (strcmp(fields[i][0], field) == 0) {
            free(fields[i][1]);
            fields[i][1] = strdup(value);
            return 0;
        }
    }

    return -1;
}

int get_field_value(char *fields[][MAX_FIELD_WIDTH], char *field, char *buffer,
                     int size, char *prompt) {
    int i;

    for (i = 0; fields[i][0] != NULL; i++) {
        if (strcmp(fields[i][0], field) == 0) {
            if (fields[i][1] != NULL) {
                snprintf(buffer, size, "%s", fields[i][1]);
            } else {
                if (get_trimmed_line(buffer, size, prompt) < 0) {
                    return -1;
                }
            }
            if (set_field(fields, field, buffer) < 0) {
                return -1;
            }
            return 0;
        }
    }

    return -1;
}

int parse_fields(char *fields[][MAX_FIELD_WIDTH], char *line) {
    char *field, *value;
    int i;

    field = strtok(line, " ");
    while (field != NULL) {
        value = strtok(NULL, " ");
        if (value == NULL) {
            return -1;
        }
        if (set_field(fields, field, value) < 0) {
            return -1;
        }
        field = strtok(NULL, " ");
    }

    for (i = 0; fields[i][0] != NULL; i++) {
        if (fields[i][1] == NULL) {
            return -1;
        }
    }

    return 0;
}

double calculate_payment(double principal, double rate, int years) {
    double monthly_rate = rate / 1200.0;
    int months = years * 12;
    return principal * monthly_rate / (1 - pow(1 + monthly_rate, -months));
}

int main(int argc, char *argv[]) {
    char buffer[INPUT_BUFFER_SIZE];
    char *fields[MAX_FIELDS][MAX_FIELD_WIDTH];
    int i, j;
    double principal, rate, payment;

    for (i = 0; i < MAX_FIELDS; i++) {
        fields[i][0] = NULL;
        fields[i][1] = NULL;
    }

    for (i = 0; fields_with_default[i] != NULL; i += 2) {
        if (set_field(fields, fields_with_default[i], fields_with_default[i + 1]) < 0) {
            fprintf(stderr, "Error: Could not set default field %s\n", fields_with_default[i]);
            return -1;
        }
    }

    if (argc > 1) {
        if (parse_fields(fields, argv[1]) < 0) {
            fprintf(stderr, "Error: Could not parse command line arguments\n");
            return -1;
        }
    } else {
        for (i = 0; fields[i][0] != NULL; i++) {
            if (get_field_value(fields, fields[i][0], buffer, INPUT_BUFFER_SIZE, "Enter ") < 0) {
                fprintf(stderr, "Error: Could not get field value %s\n", fields[i][0]);
                return -1;
            }
        }
    }

    principal = atof(fields[0][1]);
    rate = atof(fields[1][1]) / 100.0;
    payment = calculate_payment(principal, rate, atoi(fields[2][1]));

    printf("Principal: $%.2f\n", principal);
    printf("Rate: %.2f%%\n", rate * 100);
    printf("Years: %d\n", atoi(fields[2][1]));
    printf("Monthly Payment: $%.2f\n", payment);

    for (i = 0; fields[i][0] != NULL; i++) {
        free(fields[i][1]);
    }

    return 0;
}