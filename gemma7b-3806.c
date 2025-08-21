//Gemma-7B DATASET v1.0 Category: CPU usage monitor ; Style: medieval
#include <stdio.h>
#include <unistd.h>

#define MAX_MONK_COUNT 10

typedef struct Monk {
  char name[20];
  int cpu_usage;
  int state;
} Monk;

Monk monks[MAX_MONK_COUNT];

void update_monk_cpu_usage(Monk *monk) {
  monk->cpu_usage = rand() % 100;
  switch (monk->state) {
    case 0:
      monk->cpu_usage += 20;
      break;
    case 1:
      monk->cpu_usage += 10;
      break;
    case 2:
      monk->cpu_usage += 5;
      break;
  }
}

int main() {
  int i;
  for (i = 0; i < MAX_MONK_COUNT; i++) {
    monks[i].name[0] = 'A' + i;
    monks[i].cpu_usage = 0;
    monks[i].state = rand() % 2;
  }

  while (1) {
    for (i = 0; i < MAX_MONK_COUNT; i++) {
      update_monk_cpu_usage(&monks[i]);
    }

    for (i = 0; i < MAX_MONK_COUNT; i++) {
      printf("%s: CPU usage: %d%%\n", monks[i].name, monks[i].cpu_usage);
    }

    sleep(1);
  }

  return 0;
}