//MISTRAL-7B DATASET v1.0 Category: Temperature monitor ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <string.h>
#include <time.h>

#define THERM_FILE "/sys/class/therm_bus/thermal_zone*/temp"
#define BUFFER_SIZE 20

typedef struct {
    char name[32];
    int temp;
} Temperature;

Temperature temps[3];

void print_temps() {
    int i;

    puts("\n==================================================");
    puts("|              Retro Temperature Monitor           |");
    puts("|                                                |");
    puts("| Temperature readings from your system            |");
    puts("|                                                |");
    puts("==================================================\n");

    for (i = 0; i < 3; i++) {
        sprintf(temps[i].name, "Sensor %d:", i + 1);
        read_temp(i);
        printf("%s: %d°C\n", temps[i].name, temps[i].temp);
    }
}

void read_temp(int sensor) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    int temp;

    sprintf(THERM_FILE, "%s%d", THERM_FILE, sensor);

    if ((fp = fopen(THERM_FILE, "r")) == NULL) {
        perror("Error opening temperature file\n");
        exit(EXIT_FAILURE);
    }

    if (fgets(buffer, BUFFER_SIZE, fp) != NULL) {
        sscanf(buffer, "%d", &temp);
        temps[sensor].temp = temp / 1000;
    } else {
        perror("Error reading temperature data\n");
        exit(EXIT_FAILURE);
    }

    fclose(fp);
}

int main(void) {
    int i;

    puts("Initializing Retro Temperature Monitor...");

    for (i = 0; i < 3; i++) {
        read_temp(i);
    }

    while (1) {
        print_temps();
        sleep(5);
    }

    return EXIT_SUCCESS;
}