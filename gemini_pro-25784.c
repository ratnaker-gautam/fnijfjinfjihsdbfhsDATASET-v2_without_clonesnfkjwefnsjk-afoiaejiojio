//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: medieval
#include <stdio.h>

int main() {
  // Declare and initialize variables.
  int score = 0;
  int health = 100;
  int level = 1;

  // Display welcome message.
  printf("Welcome to the realm of adventure, brave adventurer!\n");

  // Level loop.
  while (level <= 10) {
    // Display level information.
    printf("\n** Level %d **\n", level);

    // Display player statistics.
    printf("Health: %d\n", health);
    printf("Score: %d\n", score);

    // Combat loop.
    while (health > 0) {
      // Calculate enemy stats.
      int enemy_health = (level + 1) * 10;
      int enemy_damage = level * 5;

      // Display enemy stats.
      printf("\nYou encounter an enemy with %d health and %d damage.\n", enemy_health, enemy_damage);

      // Combat round loop.
      while (enemy_health > 0 && health > 0) {
        // Calculate player damage.
        int damage = (level + 1) * 4;

        // Deal damage to enemy.
        enemy_health -= damage;
        printf("You deal %d damage to the enemy.\n", damage);

        // If enemy is still alive, deal damage to player.
        if (enemy_health > 0) {
          health -= enemy_damage;
          printf("The enemy deals %d damage to you.\n", enemy_damage);
        }
      }

      // If player wins, increase score and level.
      if (enemy_health <= 0) {
        score += 10;
        level++;
        printf("You have slain the enemy and leveled up! Your score is now %d.\n", score);
      } else {
        printf("You have been slain. Game over.\n");
        break;
      }
    }

    // If player dies, end the game.
  }

  return 0;
}