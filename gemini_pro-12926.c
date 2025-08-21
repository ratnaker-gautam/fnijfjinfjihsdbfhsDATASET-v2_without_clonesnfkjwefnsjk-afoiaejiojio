//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *alien;  // Alien word
  char *english; // English translation
} DictEntry;

// Dictionary of Alien-English word pairs
DictEntry dict[] = {
  {"abogus", "hello"}, {"afoo", "goodbye"}, {"agoo", "thank you"}, {"ahum", "yes"},
  {"anee", "no"}, {"aboo", "please"}, {"abee", "excuse me"}, {"aboohoo", "i'm sorry"},
  {"ahaha", "i'm happy"}, {"asad", "i'm sad"}, {"amad", "i'm angry"}, {"afraid", "i'm afraid"},
  {"alove", "i'm in love"}, {"ahungry", "i'm hungry"}, {"athirsty", "i'm thirsty"},
  {"asleepy", "i'm sleepy"}, {"asick", "i'm sick"}, {"ahot", "i'm hot"}, {"acold", "i'm cold"},
  {"awet", "i'm wet"}, {"adry", "i'm dry"}, {"awind", "i'm windy"}, {"asun", "i'm sunny"},
  {"arain", "i'm rainy"}, {"asnow", "i'm snowy"}, {"ahail", "i'm hailing"}, {"afog", "i'm foggy"},
  {"astorm", "i'm stormy"}, {"ahurricane", "i'm a hurricane"}, {"atornado", "i'm a tornado"},
  {"aearthquake", "i'm an earthquake"}, {"atsunami", "i'm a tsunami"}, {"avolcano", "i'm a volcano"},
  {"afire", "i'm a fire"}, {"aflood", "i'm a flood"}, {"adrought", "i'm a drought"},
  {"afamine", "i'm a famine"}, {"awar", "i'm a war"}, {"aplague", "i'm a plague"},
  {"adarkness", "i'm a darkness"}, {"alight", "i'm a light"}, {"agood", "i'm good"},
  {"abad", "i'm bad"}, {"abeautiful", "i'm beautiful"}, {"augly", "i'm ugly"},
  {"asmall", "i'm small"}, {"abig", "i'm big"}, {"atall", "i'm tall"}, {"ashort", "i'm short"},
  {"athin", "i'm thin"}, {"afat", "i'm fat"}, {"ayoung", "i'm young"}, {"aold", "i'm old"},
  {"amale", "i'm a male"}, {"afemale", "i'm a female"}, {"aboy", "i'm a boy"}, {"agirl", "i'm a girl"},
  {"aman", "i'm a man"}, {"awoman", "i'm a woman"}, {"afather", "i'm a father"}, {"amoth", "i'm a mother"},
  {"abrother", "i'm a brother"}, {"asister", "i'm a sister"}, {"afriend", "i'm a friend"},
  {"anenemy", "i'm an enemy"}, {"ateacher", "i'm a teacher"}, {"astudent", "i'm a student"},
  {"adoctor", "i'm a doctor"}, {"anurse", "i'm a nurse"}, {"apoliceman", "i'm a policeman"},
  {"afireman", "i'm a fireman"}, {"asoldier", "i'm a soldier"}, {"asailor", "i'm a sailor"},
  {"apilot", "i'm a pilot"}, {"anastronaut", "i'm an astronaut"}, {"ascientist", "i'm a scientist"},
  {"aanimal", "i'm an animal"}, {"acat", "i'm a cat"}, {"adog", "i'm a dog"}, {"ahorse", "i'm a horse"},
  {"acow", "i'm a cow"}, {"apig", "i'm a pig"}, {"asheep", "i'm a sheep"}, {"agoat", "i'm a goat"},
  {"achicken", "i'm a chicken"}, {"aduck", "i'm a duck"}, {"agoose", "i'm a goose"}, {"aturkey", "i'm a turkey"},
  {"abird", "i'm a bird"}, {"afish", "i'm a fish"}, {"areptile", "i'm a reptile"},
  {"anamphibian", "i'm an amphibian"}, {"ainsect", "i'm an insect"}, {"aspider", "i'm a spider"},
  {"asnake", "i'm a snake"}, {"alizard", "i'm a lizard"}, {"aturtle", "i'm a turtle"},
  {"afrog", "i'm a frog"}, {"atoad", "i'm a toad"}, {"anewt", "i'm a newt"}, {"asal", "i'm a salamander"},
  {"aworm", "i'm a worm"}, {"aslug", "i'm a slug"}, {"asnail", "i'm a snail"}, {"aclam", "i'm a clam"},
  {"anoyster", "i'm an oyster"}, {"amussel", "i'm a mussel"}, {"ascallop", "i'm a scallop"},
  {"ashrimp", "i'm a shrimp"}, {"alobster", "i'm a lobster"}, {"acrab", "i'm a crab"},
  {"astarfish", "i'm a starfish"}, {"aseaurchin", "i'm a sea urchin"}, {"aseahorse", "i'm a seahorse"},
  {"ajellyfish", "i'm a jellyfish"}, {"anoctopus", "i'm an octopus"}, {"asquid", "i'm a squid"},
  {"acuttlefish", "i'm a cuttlefish"}, {"amussel", "i'm a mussel"}, {"aclam", "i'm a clam"},
  {"anoyster", "i'm an oyster"}, {"ascallop", "i'm a scallop"}, {"ashrimp", "i'm a shrimp"},
  {"alobster", "i'm a lobster"}, {"acrab", "i'm a crab"}, {"astarfish", "i'm a starfish"},
  {"aseaurchin", "i'm a sea urchin"}, {"aseahorse", "i'm a seahorse"}, {"ajellyfish", "i'm a jellyfish"},
  {"anoctopus", "i'm an octopus"}, {"asquid", "i'm a squid"}, {"acuttlefish", "i'm a cuttlefish"}
};

// Number of entries in the dictionary
#define NUM_ENTRIES (sizeof(dict) / sizeof(DictEntry))

// Translate an Alien word to English
char *alienToEnglish(char *alien) {
  for (int i = 0; i < NUM_ENTRIES; i++) {
    if (strcmp(alien, dict[i].alien) == 0) {
      return dict[i].english;
    }
  }
  return NULL; // Not found
}

// Translate an English word to Alien
char *englishToAlien(char *english) {
  for (int i = 0; i < NUM_ENTRIES; i++) {
    if (strcmp(english, dict[i].english) == 0) {
      return dict[i].alien;
    }
  }
  return NULL; // Not found
}

// Main function
int main() {
  char *alien = "abogus";
  char *english = "hello";

  // Translate Alien to English
  char *englishTranslation = alienToEnglish(alien);
  if (englishTranslation != NULL) {
    printf("%s => %s\n", alien, englishTranslation);
  } else {
    printf("Alien word %s not found in dictionary.\n", alien);
  }

  // Translate English to Alien
  char *alienTranslation = englishToAlien(english);
  if (alienTranslation != NULL) {
    printf("%s => %s\n", english, alienTranslation);
  } else {
    printf("English word %s not found in dictionary.\n", english);
  }

  return 0;
}