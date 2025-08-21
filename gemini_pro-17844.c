//GEMINI-pro DATASET v1.0 Category: Color Code Converter ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the color code structure
typedef struct {
  char *name;
  int red;
  int green;
  int blue;
} ColorCode;

// Define an array of color codes
ColorCode colorCodes[] = {
  { "Black", 0, 0, 0 },
  { "White", 255, 255, 255 },
  { "Red", 255, 0, 0 },
  { "Green", 0, 255, 0 },
  { "Blue", 0, 0, 255 },
  { "Yellow", 255, 255, 0 },
  { "Magenta", 255, 0, 255 },
  { "Cyan", 0, 255, 255 },
  { "Gray", 128, 128, 128 },
  { "Orange", 255, 128, 0 },
  { "Purple", 128, 0, 128 },
  { "Brown", 165, 42, 42 },
  { "Pink", 255, 192, 203 },
  { "Teal", 0, 128, 128 },
  { "Navy", 0, 0, 128 },
  { "Maroon", 128, 0, 0 },
  { "Olive", 128, 128, 0 },
  { "Silver", 192, 192, 192 },
  { "Gold", 255, 215, 0 },
  { "Aquamarine", 127, 255, 212 },
  { "Chartreuse", 127, 255, 0 },
  { "Chocolate", 210, 105, 30 },
  { "Coral", 255, 127, 80 },
  { "Crimson", 220, 20, 60 },
  { "Goldenrod", 218, 165, 32 },
  { "Indigo", 75, 0, 130 },
  { "Khaki", 240, 230, 140 },
  { "Lavender", 230, 230, 250 },
  { "Lime", 0, 255, 0 },
  { "Magenta", 255, 0, 255 },
  { "Maroon", 128, 0, 0 },
  { "Mint", 189, 252, 201 },
  { "Mustard", 255, 219, 88 },
  { "Navy", 0, 0, 128 },
  { "Olive", 128, 128, 0 },
  { "Orange", 255, 128, 0 },
  { "Peach", 255, 228, 181 },
  { "Pink", 255, 192, 203 },
  { "Plum", 221, 160, 221 },
  { "Purple", 128, 0, 128 },
  { "Red", 255, 0, 0 },
  { "Rose", 255, 0, 127 },
  { "Royal Blue", 65, 105, 225 },
  { "Saddle Brown", 139, 69, 19 },
  { "Salmon", 250, 128, 114 },
  { "Sea Green", 46, 139, 87 },
  { "Silver", 192, 192, 192 },
  { "Slate Gray", 112, 128, 144 },
  { "Spring Green", 0, 255, 127 },
  { "Steel Blue", 70, 130, 180 },
  { "Tan", 210, 180, 140 },
  { "Teal", 0, 128, 128 },
  { "Tomato", 255, 99, 71 },
  { "Turquoise", 64, 224, 208 },
  { "Violet", 238, 130, 238 },
  { "Wheat", 245, 222, 179 },
  { "Yellow", 255, 255, 0 },
  { "Yellow Green", 154, 205, 50 }
};

// Get the number of color codes
int numColorCodes = sizeof(colorCodes) / sizeof(ColorCode);

// Print the color code table
void printColorCodeTable() {
  printf("Color Code Table\n");
  printf("---------------\n");
  for (int i = 0; i < numColorCodes; i++) {
    printf("%-10s %3d %3d %3d\n", colorCodes[i].name, colorCodes[i].red, colorCodes[i].green, colorCodes[i].blue);
  }
}

// Convert a color name to a color code
ColorCode *getColorCode(char *name) {
  for (int i = 0; i < numColorCodes; i++) {
    if (strcmp(name, colorCodes[i].name) == 0) {
      return &colorCodes[i];
    }
  }
  return NULL;
}

// Get the color code from the user
ColorCode *getUserColorCode() {
  char name[100];
  printf("Enter the color name: ");
  scanf("%s", name);
  return getColorCode(name);
}

// Print the color code
void printColorCode(ColorCode *colorCode) {
  printf("Color Code: %s (%d, %d, %d)\n", colorCode->name, colorCode->red, colorCode->green, colorCode->blue);
}

// Main function
int main() {
  // Print the color code table
  printColorCodeTable();

  // Get the color code from the user
  ColorCode *colorCode = getUserColorCode();

  // Print the color code
  printColorCode(colorCode);

  return 0;
}