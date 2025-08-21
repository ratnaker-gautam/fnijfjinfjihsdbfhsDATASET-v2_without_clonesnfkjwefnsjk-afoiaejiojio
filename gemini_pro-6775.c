//GEMINI-pro DATASET v1.0 Category: Disk space analyzer ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/statvfs.h>
#endif

int main() {
  // Prepare to be blown away by this disk space analyzer extraordinaire!

  // Declare our variables like a pro
  uint64_t totalBytes;
  uint64_t freeBytes;
  uint64_t usedBytes;

#ifdef _WIN32
  // Windows-specific sorcery to get disk usage info
  ULARGE_INTEGER totalBytesLi;
  ULARGE_INTEGER freeBytesLi;
  if (!GetDiskFreeSpaceEx("C:", &freeBytesLi, &totalBytesLi, NULL)) {
    perror("GetDiskFreeSpaceEx failed");
    return EXIT_FAILURE;
  }
  totalBytes = totalBytesLi.QuadPart;
  freeBytes = freeBytesLi.QuadPart;
#else
  // Unix-style voodoo for disk usage details
  struct statvfs buf;
  if (statvfs("/", &buf) != 0) {
    perror("statvfs failed");
    return EXIT_FAILURE;
  }
  totalBytes = buf.f_blocks * buf.f_bsize;
  freeBytes = buf.f_bfree * buf.f_bsize;
#endif

  // Calculate used bytes with mathematical wizardry
  usedBytes = totalBytes - freeBytes;

  // Prepare to display our findings in a mesmerizing manner!
  printf("Oh my, the C drive has a total of %llu bytes!\n", totalBytes);
  printf("But wait, there's more! Of those, a generous %llu bytes are still free.\n", freeBytes);
  printf("However, don't forget the %llu bytes that are currently being used.\n", usedBytes);

  // End with a resounding exclamation point!
  return EXIT_SUCCESS;
}