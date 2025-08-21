//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: real-life
void main() {
  int i, j, k;
  int process_id[3] = {0, 1, 2};
  int arrival_time[3] = {0, 2, 4};
  int burst_time[3] = {5, 3, 2};
  int priority[3] = {1, 2, 3};

  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      if (arrival_time[i] < arrival_time[j]) {
        int temp = arrival_time[i];
        arrival_time[i] = arrival_time[j];
        arrival_time[j] = temp;
      }
    }
  }

  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      if (burst_time[i] < burst_time[j]) {
        int temp = burst_time[i];
        burst_time[i] = burst_time[j];
        burst_time[j] = temp;
      }
    }
  }

  for (i = 0; i < 3; i++) {
    for (j = 0; j < 3; j++) {
      if (priority[i] < priority[j]) {
        int temp = priority[i];
        priority[i] = priority[j];
        priority[j] = temp;
      }
    }
  }

  int total_time = 0;
  for (i = 0; i < 3; i++) {
    total_time += burst_time[i];
  }

  int completion_time[3];
  for (i = 0; i < 3; i++) {
    completion_time[i] = arrival_time[i] + burst_time[i];
  }

  int turnaround_time[3];
  for (i = 0; i < 3; i++) {
    turnaround_time[i] = completion_time[i] - arrival_time[i];
  }

  int waiting_time[3];
  for (i = 0; i < 3; i++) {
    waiting_time[i] = turnaround_time[i] - burst_time[i];
  }

  printf("Process ID\tArrival Time\tBurst Time\tPriority\tCompletion Time\tTurnaround Time\tWaiting Time\n");
  for (i = 0; i < 3; i++) {
    printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\t\t%d\n", process_id[i], arrival_time[i], burst_time[i], priority[i], completion_time[i], turnaround_time[i], waiting_time[i]);
  }
}