//Falcon2-11B DATASET v1.0 Category: Task Scheduler ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int id;
    char* name;
    int priority;
} Task;

int main() {
    // Create an array of tasks
    Task tasks[] = {
        {1, "Task 1", 5},
        {2, "Task 2", 3},
        {3, "Task 3", 1},
        {4, "Task 4", 4},
        {5, "Task 5", 2}
    };
    
    // Define the maximum priority
    int max_priority = 5;
    
    // Define the task scheduler function
    void scheduler(Task* tasks, int time_interval) {
        int index = 0;
        int current_time = 0;
        int highest_priority = -1;
        
        // Loop until all tasks have been executed
        while (index < 5) {
            // Get the current task
            Task current_task = tasks[index];
            
            // Check if the task can be executed
            if (current_time >= current_task.priority) {
                // Execute the task
                printf("%s\n", current_task.name);
                
                // Update the task's execution time
                current_time += time_interval;
                
                // Find the highest priority task that is still in the array
                highest_priority = -1;
                for (int i = 0; i < 5; i++) {
                    if (tasks[i].priority > highest_priority) {
                        highest_priority = tasks[i].priority;
                    }
                }
                
                // Update the task's priority
                current_task.priority = highest_priority;
                
                // Move to the next task
                index++;
            }
        }
    }
    
    // Call the scheduler function with a time interval of 1000 milliseconds
    scheduler(tasks, 1000);
    
    // Print the output
    printf("Task ID\tName\tExecution Time\n");
    printf("------------\t-------\t---------------\n");
    printf("%d\t%s\t%d\n", tasks[0].id, tasks[0].name, tasks[0].priority);
    printf("%d\t%s\t%d\n", tasks[1].id, tasks[1].name, tasks[1].priority);
    printf("%d\t%s\t%d\n", tasks[2].id, tasks[2].name, tasks[2].priority);
    printf("%d\t%s\t%d\n", tasks[3].id, tasks[3].name, tasks[3].priority);
    printf("%d\t%s\t%d\n", tasks[4].id, tasks[4].name, tasks[4].priority);
    printf("------------\t-------\t---------------\n");
    
    return 0;
}