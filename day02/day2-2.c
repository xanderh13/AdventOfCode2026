#include <stdio.h>
#include <stdlib.h>


int main (int argc, char *argv[])
{
  if (argc != 2) {
    fprintf(stderr, "USAGE: ./day2 foo.txt\n");
    return -1;
  }

  FILE *f = fopen(argv[1], "r");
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
      }
  }

  long sum = 1; // start at 1 so loop accounts for red too
  for (int i = 0; i < 6; ++i)
      sum += 5 + 6 * (count[i] - 1);

  printf("%ld\n", sum);
}
