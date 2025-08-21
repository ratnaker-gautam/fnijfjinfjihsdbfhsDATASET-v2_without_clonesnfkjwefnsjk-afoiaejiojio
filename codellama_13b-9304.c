//Code Llama-13B DATASET v1.0 Category: Temperature monitor ; Style: modular
// temperature_monitor.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <math.h>

#define MAX_DATA_POINTS 100
#define MAX_LINE_LENGTH 1024
#define DEG_PER_C 1000

typedef struct {
  float temperature;
  time_t timestamp;
} data_point_t;

void read_temperature(data_point_t *data) {
  FILE *fp = popen("cat /sys/class/thermal/thermal_zone0/temp", "r");
  if (!fp) {
    perror("Failed to open temperature file");
    exit(1);
  }
  fscanf(fp, "%f", &data->temperature);
  pclose(fp);
  data->temperature /= DEG_PER_C;
  data->timestamp = time(NULL);
}

void print_temperature(data_point_t *data) {
  printf("Temperature: %.2f C (%s)\n", data->temperature, ctime(&data->timestamp));
}

void monitor_temperature(data_point_t *data, int interval) {
  while (1) {
    read_temperature(data);
    print_temperature(data);
    sleep(interval);
  }
}

int main(int argc, char *argv[]) {
  int interval = 1;
  if (argc > 1) {
    interval = atoi(argv[1]);
  }
  data_point_t data;
  monitor_temperature(&data, interval);
  return 0;
}