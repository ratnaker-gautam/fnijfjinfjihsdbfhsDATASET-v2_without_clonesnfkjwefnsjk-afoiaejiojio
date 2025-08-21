//Code Llama-13B DATASET v1.0 Category: Fitness Tracker ; Style: surprised
void main() {
  int age = 25;
  int weight = 70;
  int height = 170;
  int bmi = 25;
  int goal_weight = 60;
  int goal_bmi = 18.5;
  int goal_steps = 10000;
  int steps_today = 5000;
  int calories_burnt = 2000;
  int distance_travelled = 10;
  int hours_slept = 7;
  int hours_worked = 8;
  int stress_level = 5;
  int motivation_level = 7;
  int progress = 0;
  int progress_goal = 0;
  int streak = 0;
  int streak_goal = 7;
  int days_tracked = 30;

  // Calculate progress towards goals
  progress = (steps_today / goal_steps) * 100;
  progress_goal = (progress / days_tracked) * 100;

  // Calculate streak
  if (progress >= progress_goal) {
    streak++;
  } else {
    streak = 0;
  }

  // Print results
  printf("Your current fitness tracker progress:\n");
  printf("Age: %d\n", age);
  printf("Weight: %d kg\n", weight);
  printf("Height: %d cm\n", height);
  printf("BMI: %d\n", bmi);
  printf("Goal weight: %d kg\n", goal_weight);
  printf("Goal BMI: %d\n", goal_bmi);
  printf("Goal steps: %d\n", goal_steps);
  printf("Steps today: %d\n", steps_today);
  printf("Calories burned: %d\n", calories_burnt);
  printf("Distance travelled: %d km\n", distance_travelled);
  printf("Hours slept: %d hours\n", hours_slept);
  printf("Hours worked: %d hours\n", hours_worked);
  printf("Stress level: %d\n", stress_level);
  printf("Motivation level: %d\n", motivation_level);
  printf("Progress towards goals: %d%%\n", progress);
  printf("Progress goal: %d%%\n", progress_goal);
  printf("Streak: %d days\n", streak);
  printf("Streak goal: %d days\n", streak_goal);
  printf("Days tracked: %d days\n", days_tracked);
}