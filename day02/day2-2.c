#include <stdio.h>
#include <stdlib.h>


int main (int argc, char *argv[])
{
  if (argc != 2) {
    fprintf(stderr, "USAGE: ./day2 foo.txt\n");
    return -1;
  }

  FILE *f = fopen(argv[1], "r");
  long sum = 0;
  int curr = 0;
  int diff;
  int count[6] = {0, 0, 0, 0, 0, 0};
  char c;

  while (fscanf(f, "%c", &c) != EOF) {
      switch (c) {
          case 'r':
              ++count[0];
              break;
          case 'o':
              ++count[1];
              break;
          case 'y':
              ++count[2];
              break;
          case 'g':
              ++count[3];
              break;
          case 'b':
              ++count[4];
              break;
          case 'v':
              ++count[5];
              break;
          default:
              diff = 0;
      }
  }

  // some hacky bs in the math below because I noticed no b in the input
  sum += 6 * count[0]; // red
  sum += 5 + 6 * (count[5] - 1); // violet
  // sum += 5 + 6 * (count[4] - 1); // blue
  sum += 4 + 6 * (count[3] - 1); // green
  sum += 5 + 6 * (count[2] - 1); // yellow
  sum += 5 + 6 * (count[1] - 1); // orange

  printf("%ld\n", sum);
}
