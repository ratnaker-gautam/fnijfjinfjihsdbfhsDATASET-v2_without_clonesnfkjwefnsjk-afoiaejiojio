//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: mind-bending
// Embark on a cerebral odyssey through the labyrinthine realms of CPU scheduling algorithms!

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// An enigmatic structure, a gateway to the subconscious of the CPU
typedef struct Process {
  char *name;
  int arrival_time;
  int burst_time;
  int remaining_time;
  bool completed;
} Process;

// A surreal array, a vortex of swirling processes
Process processes[] = {
  {"Enigma", 0, 4, 0, false},
  {"Paradox", 1, 3, 0, false},
  {"Illusion", 2, 2, 0, false},
  {"Dream", 3, 1, 0, false},
  {"Mirage", 4, 2, 0, false},
};

// A cryptic function, a harbinger of chaos and order
int compare_processes(const void *a, const void *b) {
  Process *process_a = *(Process **)a;
  Process *process_b = *(Process **)b;
  return process_a->arrival_time - process_b->arrival_time;
}

// A labyrinthine function, a dance of time and computation
void round_robin_scheduling(int quantum) {
  printf("Round Robin Scheduling Commences!\n");

  // A swirling quantum of time, dictating the rhythm of the dance
  for (int time = 0;; time++) {
    bool all_completed = true;

    // A hypnotic for-loop, traversing the ethereal realm of processes
    for (int i = 0; i < sizeof(processes) / sizeof(Process); i++) {
      Process *process = &processes[i];

      // If the process has not completed its sojourn yet
      if (!process->completed) {
        all_completed = false;

        // Grant the process its ephemeral existence
        printf("%s running at %d\n", process->name, time);

        // Decrement the remaining time, a fleeting illusion
        process->remaining_time--;

        // If the process has exhausted its allotted time, it vanishes
        if (process->remaining_time == 0) {
          process->completed = true;
          printf("%s completed at %d\n", process->name, time);
        }
      }

      // If the time slice has expired, suspend the process's execution
      if (time % quantum == 0) {
        break;
      }
    }

    // If all processes have completed their earthly journey, the dance is over
    if (all_completed) {
      break;
    }
  }
}

// An elusive function, a testament to the ephemeral nature of time
void first_come_first_serve_scheduling() {
  printf("First Come First Serve Scheduling Emerges from the Shadows!\n");

  // A graceful for-loop, guiding processes through the corridors of time
  for (int i = 0; i < sizeof(processes) / sizeof(Process); i++) {
    Process *process = &processes[i];

    // The process awakens, ready to seize its moment
    printf("%s running at %d\n", process->name, process->arrival_time);

    // The process toils tirelessly, its time dwindling with each step
    for (int j = 0; j < process->burst_time; j++) {
      printf("%s running at %d\n", process->name, process->arrival_time + j);
    }

    // The process fades into oblivion, its task complete
    printf("%s completed at %d\n", process->name, process->arrival_time + process->burst_time - 1);
  }
}

int main() {
  // Sort the processes by their arrival time, a celestial ballet
  qsort(processes, sizeof(processes) / sizeof(Process), sizeof(Process), compare_processes);

  // Begin the round robin scheduling algorithm, a dance of time allocation
  round_robin_scheduling(2);

  printf("\n");

  // Commence the first come first serve scheduling algorithm, a linear progression
  first_come_first_serve_scheduling();

  return 0;
}