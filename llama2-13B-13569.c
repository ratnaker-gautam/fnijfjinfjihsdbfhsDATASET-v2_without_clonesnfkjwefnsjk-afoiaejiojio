//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: shocked
// Oh my gosh, I can't believe I have to sort this list! 😱
void sortList(int list[], int n) {
  // Okay, let's get started... 💪
  int i, j, temp;

  // First, let's compare the first two elements 👀
  if (list[0] > list[1]) {
    // Swap them! 💥
    temp = list[0];
    list[0] = list[1];
    list[1] = temp;
  }

  // Now, let's compare the second and third elements 👀
  if (list[1] > list[2]) {
    // Swap them! 💥
    temp = list[1];
    list[1] = list[2];
    list[2] = temp;
  }

  // Keep comparing and swapping until the end of the list 🔀
  for (i = 2; i < n; i++) {
    for (j = 0; j < n - i; j++) {
      if (list[j] > list[j + 1]) {
        // Swap them! 💥
        temp = list[j];
        list[j] = list[j + 1];
        list[j + 1] = temp;
      }
    }
  }

  // We made it! 🎉
  return;
}

int main() {
  int list[] = {3, 2, 1, 4, 5, 6};
  int n = sizeof(list) / sizeof(list[0]);

  // Let's sort the list! 💪
  sortList(list, n);

  // Print the sorted list 📝
  for (int i = 0; i < n; i++) {
    printf("%d ", list[i]);
  }

  return 0;
}