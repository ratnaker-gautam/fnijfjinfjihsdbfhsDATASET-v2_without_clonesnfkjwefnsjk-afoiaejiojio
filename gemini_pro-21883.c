//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

// The Montagues and Capulets
char *Montagues[] = {
  "Romeo", "Juliet", "Tybalt", "Mercutio", "Benvolio", "Friar Laurence",
  "Escalus", "Paris", "Montague"
};

char *Capulets[] = {
  "Rosaline", "Lady Capulet", "Lord Capulet", "Nurse", "Tybalt"
};

// The play's scenes
char *Scenes[] = {
  "Prologue", "Scene I", "Scene II", "Scene III", "Scene IV", "Scene V",
  "Scene VI", "Scene VII", "Epilogue"
};

// The play's acts
char *Acts[] = {
  "Act I", "Act II", "Act III", "Act IV", "Act V"
};

// The play's characters
struct Character {
  char *name;
  char *family;
  int age;
};

// The play's story
struct Story {
  char *title;
  int year;
  char *author;
};

// Print the play's characters
void print_characters(struct Character *characters, int num_characters) {
  for (int i = 0; i < num_characters; i++) {
    printf("%s (%s, %d years old)\n", characters[i].name,
           characters[i].family, characters[i].age);
  }
}

// Print the play's story
void print_story(struct Story *story) {
  printf("%s (%d) by %s\n", story->title, story->year, story->author);
}

// Print the play's scenes
void print_scenes(char **scenes, int num_scenes) {
  for (int i = 0; i < num_scenes; i++) {
    printf("%s\n", scenes[i]);
  }
}

// Print the play's acts
void print_acts(char **acts, int num_acts) {
  for (int i = 0; i < num_acts; i++) {
    printf("%s\n", acts[i]);
  }
}

// Print the play's information
void print_play(struct Story *story, struct Character *characters,
                int num_characters, char **scenes, int num_scenes,
                char **acts, int num_acts) {
  printf("**%s**\n", story->title);
  printf("**Characters:**\n");
  print_characters(characters, num_characters);
  printf("**Story:**\n");
  print_story(story);
  printf("**Scenes:**\n");
  print_scenes(scenes, num_scenes);
  printf("**Acts:**\n");
  print_acts(acts, num_acts);
}

// Main function
int main() {
  // Create the play's characters
  struct Character characters[] = {
    {"Romeo", "Montague", 16},
    {"Juliet", "Capulet", 14},
    {"Tybalt", "Capulet", 18},
    {"Mercutio", "Montague", 20},
    {"Benvolio", "Montague", 17},
    {"Friar Laurence", "Monk", 60},
    {"Escalus", "Prince", 50},
    {"Paris", "Count", 19},
    {"Montague", "Father of Romeo", 50},
    {"Lady Capulet", "Mother of Juliet", 40},
    {"Lord Capulet", "Father of Juliet", 45},
    {"Nurse", "Juliet's nurse", 40}
  };

  // Create the play's story
  struct Story story = {
    "Romeo and Juliet",
    1597,
    "William Shakespeare"
  };

  // Create the play's scenes
  char *scenes[] = {
    "Prologue",
    "Act I, Scene I: A public place in Verona",
    "Act I, Scene II: A street in Verona",
    "Act I, Scene III: A room in Capulet's house",
    "Act I, Scene IV: A street in Verona",
    "Act I, Scene V: A room in Capulet's house",
    "Act II, Scene I: A street in Verona",
    "Act II, Scene II: A room in Capulet's house",
    "Act II, Scene III: A street in Verona",
    "Act II, Scene IV: A room in Capulet's house",
    "Act II, Scene V: A street in Verona",
    "Act II, Scene VI: A room in Friar Laurence's cell",
    "Act III, Scene I: A street in Verona",
    "Act III, Scene II: A room in Capulet's house",
    "Act III, Scene III: A street in Verona",
    "Act III, Scene IV: A room in Friar Laurence's cell",
    "Act III, Scene V: A street in Verona",
    "Act IV, Scene I: A room in Friar Laurence's cell",
    "Act IV, Scene II: A room in Capulet's house",
    "Act IV, Scene III: A street in Verona",
    "Act IV, Scene IV: A room in Friar Laurence's cell",
    "Act IV, Scene V: A street in Verona",
    "Act V, Scene I: A street in Verona",
    "Act V, Scene II: A room in Friar Laurence's cell",
    "Act V, Scene III: A tomb near Verona",
    "Epilogue"
  };

  // Create the play's acts
  char *acts[] = {
    "Act I",
    "Act II",
    "Act III",
    "Act IV",
    "Act V"
  };

  // Print the play's information
  print_play(&story, characters, sizeof(characters) / sizeof(characters[0]),
            scenes, sizeof(scenes) / sizeof(scenes[0]), acts,
            sizeof(acts) / sizeof(acts[0]));

  return 0;
}