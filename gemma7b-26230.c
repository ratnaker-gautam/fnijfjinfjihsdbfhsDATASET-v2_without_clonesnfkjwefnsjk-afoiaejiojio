//Gemma-7B DATASET v1.0 Category: Alien Language Translator ; Style: creative
#include <stdio.h>
#include <string.h>

#define ALIENS_LANG_SIZE 20

typedef struct AlienLanguage
{
  char alien_language[ALIENS_LANG_SIZE];
  int alien_language_length;
} AlienLanguage;

AlienLanguage alien_languages[] =
{
  {"Skreeeeehhh Zzzzzzt!", 15},
  {"Blorg Zzzzt!", 12},
  {"Thzzzt Tzzzsk!", 14},
  {"Zzzzt Zeeooo!", 13},
  {"Skreeeee Hhhhrrr!", 16},
  {"Blorg Bzzzt!", 13},
  {"Thzzzt Thhhhrrr!", 15},
  {"Zzzzt Zzzzzz!", 14},
  {"Skreeeee aaa!", 12},
  {"Blorg Oozz!", 10},
  {"Thzzzt Tzzzskk!", 13},
  {"Zzzzt Zeeooo!", 13},
  {"Skreeeee Hhhhrrr!", 16},
  {"Blorg Bzzzt!", 13},
  {"Thzzzt Thhhhrrr!", 15},
  {"Zzzzt Zzzzzz!", 14},
  {"Skreeeee aaa!", 12},
  {"Blorg Oozz!", 10},
  {"Thzzzt Tzzzskk!", 13},
  {"Zzzzt Zeeooo!", 13}
};

int alien_language_translate(char *alien_language)
{
  int i = 0;
  for (i = 0; i < ALIENS_LANG_SIZE; i++)
  {
    if (strcmp(alien_language, alien_languages[i].alien_language) == 0)
    {
      return alien_languages[i].alien_language_length;
    }
  }

  return -1;
}

int main()
{
  char alien_language[20] = "Skreeeee Hhhhrrr!";
  int alien_language_length = alien_language_translate(alien_language);

  if (alien_language_length != -1)
  {
    printf("The length of the alien language is: %d", alien_language_length);
  }
  else
  {
    printf("The alien language is not found.");
  }

  return 0;
}