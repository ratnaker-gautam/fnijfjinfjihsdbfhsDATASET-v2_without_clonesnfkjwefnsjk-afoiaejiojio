//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: configurable
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

typedef enum {
  RAM_USAGE_PERCENT,
  RAM_USAGE_BYTES
} RamUsageMode;

typedef struct {
  RamUsageMode mode;
  int refresh_interval;
  int debug;
} Config;

void print_help(char *argv[]) {
  printf("Usage: %s [options]\n", argv[0]);
  printf("Options:\n");
  printf("  -m <mode>     Set the RAM usage mode (percent or bytes)\n");
  printf("  -r <interval> Set the refresh interval in seconds\n");
  printf("  -d            Enable debug mode\n");
  printf("  -h            Display this help and exit\n");
}

int parse_args(int argc, char *argv[], Config *config) {
  int opt;

  while ((opt = getopt(argc, argv, "m:r:dh")) != -1) {
    switch (opt) {
      case 'm':
        if (strcmp(optarg, "percent") == 0) {
          config->mode = RAM_USAGE_PERCENT;
        } else if (strcmp(optarg, "bytes") == 0) {
          config->mode = RAM_USAGE_BYTES;
        } else {
          fprintf(stderr, "Invalid RAM usage mode '%s'\n", optarg);
          return -1;
        }
        break;
      case 'r':
        config->refresh_interval = atoi(optarg);
        break;
      case 'd':
        config->debug = 1;
        break;
      case 'h':
        print_help(argv);
        exit(0);
      default:
        fprintf(stderr, "Unknown option '%c'\n", opt);
        return -1;
    }
  }

  return 0;
}

int get_ram_usage(RamUsageMode mode, long *total, long *used) {
  FILE *fp;
  char buf[1024];
  long long total_kb, free_kb, buffers_kb, cached_kb;

  if ((fp = fopen("/proc/meminfo", "r")) == NULL) {
    perror("fopen");
    return -1;
  }

  while (fgets(buf, sizeof(buf), fp)) {
    if (sscanf(buf, "MemTotal: %lld kB", &total_kb) == 1) {
      *total = total_kb;
    } else if (sscanf(buf, "MemFree: %lld kB", &free_kb) == 1) {
      *used = *total - free_kb;
    } else if (sscanf(buf, "Buffers: %lld kB", &buffers_kb) == 1) {
      *used += buffers_kb;
    } else if (sscanf(buf, "Cached: %lld kB", &cached_kb) == 1) {
      *used += cached_kb;
    }
  }

  fclose(fp);

  if (mode == RAM_USAGE_PERCENT) {
    *used = (*used * 100) / *total;
  }

  return 0;
}

int main(int argc, char *argv[]) {
  Config config = {
    .mode = RAM_USAGE_PERCENT,
    .refresh_interval = 1,
    .debug = 0
  };
  long total_ram, used_ram;
  int i;

  if (parse_args(argc, argv, &config) != 0) {
    return -1;
  }

  if (config.debug) {
    printf("Config:\n");
    printf("  mode: %d\n", config.mode);
    printf("  refresh_interval: %d\n", config.refresh_interval);
    printf("  debug: %d\n", config.debug);
  }

  for (i = 0;; i++) {
    if (get_ram_usage(config.mode, &total_ram, &used_ram) != 0) {
      perror("get_ram_usage");
      return -1;
    }

    if (config.mode == RAM_USAGE_PERCENT) {
      printf("RAM usage: %ld%%\n", used_ram);
    } else {
      printf("RAM usage: %ld bytes\n", used_ram);
    }

    sleep(config.refresh_interval);
  }

  return 0;
}