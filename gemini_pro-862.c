//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the surrealist movie rating system
typedef enum {
  EQUINOXIAL,
  AURORAL,
  LUNAR,
  SOLAR,
  STELLAR
} SurrealistMovieRating;

// Generate a random surrealist movie rating
SurrealistMovieRating generateRating() {
  // Seed the random number generator
  srand(time(NULL));

  // Generate a random number between 0 and 4
  int random_number = rand() % 5;

  // Return the corresponding surrealist movie rating
  switch (random_number) {
    case 0:
      return EQUINOXIAL;
    case 1:
      return AURORAL;
    case 2:
      return LUNAR;
    case 3:
      return SOLAR;
    case 4:
      return STELLAR;
    default:
      return EQUINOXIAL;
  }
}

// Print a surrealist movie rating
void printRating(SurrealistMovieRating rating) {
  switch (rating) {
    case EQUINOXIAL:
      printf("Equinoxial: A cinematic experience that transcends the boundaries of time and space, leaving you in a state of ethereal suspension.");
      break;
    case AURORAL:
      printf("Auroral: A visual feast that unfolds like a celestial ballet, illuminating the hidden depths of your subconscious.");
      break;
    case LUNAR:
      printf("Lunar: A haunting and enigmatic tale that lingers in the shadows, casting a spell that evokes both wonder and trepidation.");
      break;
    case SOLAR:
      printf("Solar: A radiant and life-affirming film that bursts forth with an energy that invigorates the soul and sets the spirit ablaze.");
      break;
    case STELLAR:
      printf("Stellar: A cinematic masterpiece that reaches beyond the stars, leaving an indelible imprint on the cosmic tapestry of your imagination.");
      break;
    default:
      printf("Equinoxial: A cinematic experience that transcends the boundaries of time and space, leaving you in a state of ethereal suspension.");
  }
}

// Main function
int main() {
  // Generate a random surrealist movie rating
  SurrealistMovieRating rating = generateRating();

  // Print the surrealist movie rating
  printRating(rating);

  return 0;
}