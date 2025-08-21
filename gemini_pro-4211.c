//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100

typedef struct {
  char* name;
  char* description;
  int num_exits;
  int* exits;
} Room;

typedef struct {
  char* name;
  int health;
  int attack;
  int defense;
} Enemy;

typedef struct {
  char* name;
  int health;
  int attack;
  int defense;
} Player;

Room* rooms[MAX_ROOMS];
Enemy* enemies[MAX_ROOMS];
Player* player;

int current_room = 0;

void create_rooms() {
  // Create the rooms
  rooms[0] = malloc(sizeof(Room));
  rooms[0]->name = "The Entrance";
  rooms[0]->description = "You are standing in the entrance to a dark cave. The air is cold and damp, and the only light comes from a flickering torch on the wall.";
  rooms[0]->num_exits = 2;
  rooms[0]->exits = malloc(sizeof(int) * rooms[0]->num_exits);
  rooms[0]->exits[0] = 1;
  rooms[0]->exits[1] = 2;

  rooms[1] = malloc(sizeof(Room));
  rooms[1]->name = "The Main Hall";
  rooms[1]->description = "You are standing in the main hall of the cave. The walls are covered in strange carvings, and the air is thick with the smell of incense.";
  rooms[1]->num_exits = 3;
  rooms[1]->exits = malloc(sizeof(int) * rooms[1]->num_exits);
  rooms[1]->exits[0] = 0;
  rooms[1]->exits[1] = 2;
  rooms[1]->exits[2] = 3;

  rooms[2] = malloc(sizeof(Room));
  rooms[2]->name = "The Chamber of Secrets";
  rooms[2]->description = "You are standing in the Chamber of Secrets. The walls are lined with bookshelves, and the air is filled with the sound of dripping water.";
  rooms[2]->num_exits = 2;
  rooms[2]->exits = malloc(sizeof(int) * rooms[2]->num_exits);
  rooms[2]->exits[0] = 0;
  rooms[2]->exits[1] = 1;

  rooms[3] = malloc(sizeof(Room));
  rooms[3]->name = "The Treasury";
  rooms[3]->description = "You are standing in the Treasury. The walls are lined with gold and jewels, and the air is thick with the smell of wealth.";
  rooms[3]->num_exits = 1;
  rooms[3]->exits = malloc(sizeof(int) * rooms[3]->num_exits);
  rooms[3]->exits[0] = 1;
}

void create_enemies() {
  // Create the enemies
  enemies[0] = malloc(sizeof(Enemy));
  enemies[0]->name = "Goblin";
  enemies[0]->health = 10;
  enemies[0]->attack = 5;
  enemies[0]->defense = 2;

  enemies[1] = malloc(sizeof(Enemy));
  enemies[1]->name = "Orc";
  enemies[1]->health = 15;
  enemies[1]->attack = 7;
  enemies[1]->defense = 4;

  enemies[2] = malloc(sizeof(Enemy));
  enemies[2]->name = "Dragon";
  enemies[2]->health = 20;
  enemies[2]->attack = 10;
  enemies[2]->defense = 6;
}

void create_player() {
  // Create the player
  player = malloc(sizeof(Player));
  player->name = "Hero";
  player->health = 10;
  player->attack = 5;
  player->defense = 2;
}

void initialize_game() {
  // Create the rooms, enemies, and player
  create_rooms();
  create_enemies();
  create_player();
}

void print_room_description() {
  // Print the description of the current room
  printf("%s\n", rooms[current_room]->description);
}

void print_room_exits() {
  // Print the exits from the current room
  printf("Exits:\n");
  for (int i = 0; i < rooms[current_room]->num_exits; i++) {
    printf("%d. %s\n", i + 1, rooms[rooms[current_room]->exits[i]]->name);
  }
}

int get_player_choice() {
  // Get the player's choice
  int choice;
  printf("> ");
  scanf("%d", &choice);
  return choice;
}

void handle_player_choice(int choice) {
  // Handle the player's choice
  switch (choice) {
    case 1:
      // Move to the next room
      current_room = rooms[current_room]->exits[0];
      print_room_description();
      print_room_exits();
      break;
    case 2:
      // Attack the enemy
      attack_enemy();
      break;
    case 3:
      // Use an item
      use_item();
      break;
    case 4:
      // Quit the game
      quit_game();
      break;
    default:
      // Invalid choice
      printf("Invalid choice.\n");
      break;
  }
}

void attack_enemy() {
  // Attack the enemy
  int damage = player->attack - enemies[current_room]->defense;
  if (damage < 0) {
    damage = 0;
  }
  enemies[current_room]->health -= damage;
  printf("You attack the %s for %d damage.\n", enemies[current_room]->name, damage);
  if (enemies[current_room]->health <= 0) {
    printf("You have killed the %s.\n", enemies[current_room]->name);
    // Remove the enemy from the room
    enemies[current_room] = NULL;
  }
}

void use_item() {
  // Use an item
  printf("You don't have any items to use.\n");
}

void quit_game() {
  // Quit the game
  printf("Thank you for playing!\n");
  exit(0);
}

int main() {
  // Initialize the game
  initialize_game();

  // Print the welcome message
  printf("Welcome to the Adventure Game!\n");

  // Print the description of the current room
  print_room_description();

  // Print the exits from the current room
  print_room_exits();

  // Get the player's choice
  int choice = get_player_choice();

  // Handle the player's choice
  handle_player_choice(choice);

  return 0;
}