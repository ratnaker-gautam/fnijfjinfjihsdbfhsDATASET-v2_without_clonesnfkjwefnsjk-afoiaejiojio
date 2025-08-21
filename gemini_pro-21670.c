//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: Linus Torvalds
#include <stdio.h>

#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <time.h>

#ifdef LINUX

#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>

#define WIFI_PROC_DIR "/proc/net/wireless"

typedef struct {
  char *interface;
  int strength;
  int signal_level;
} wifi_signal;

int compare_wifi_signals(const void *a, const void *b) {
  const wifi_signal *sig1 = (const wifi_signal *)a;
  const wifi_signal *sig2 = (const wifi_signal *)b;
  return sig1->strength - sig2->strength;
}

int main(int argc, char *argv[]) {
  DIR *proc_dir;
  struct dirent *ent;
  char path[1024];
  time_t now;
  wifi_signal signals[32];
  int num_signals = 0;

  if (!(proc_dir = opendir(WIFI_PROC_DIR))) {
    perror("opendir");
    exit(EXIT_FAILURE);
  }

  while ((ent = readdir(proc_dir))) {
    if (ent->d_type != DT_DIR) {
      continue;
    }
    sprintf(path, "%s/%s/signal_dbm", WIFI_PROC_DIR, ent->d_name);
    FILE *fp = fopen(path, "r");
    if (!fp) {
      perror("fopen");
      continue;
    }
    int strength;
    fscanf(fp, "%d", &strength);
    fclose(fp);
    if (strength < -100) {
      continue;
    }
    signals[num_signals].interface = strdup(ent->d_name);
    signals[num_signals].strength = strength;
    signals[num_signals].signal_level = -strength / 3;
    num_signals++;
  }

  closedir(proc_dir);

  time(&now);
  printf("Wi-Fi signal strengths at %s:\n", ctime(&now));

  qsort(signals, num_signals, sizeof(wifi_signal), compare_wifi_signals);

  for (int i = 0; i < num_signals; i++) {
    printf("%-16s: %3d dBm (%d%%)\n", signals[i].interface, signals[i].strength, signals[i].signal_level);
    free(signals[i].interface);
  }

  return EXIT_SUCCESS;
}

#else

int main(int argc, char *argv[]) {
  printf("This program is only available on Linux systems.\n");
  return EXIT_FAILURE;
}

#endif