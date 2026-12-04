#include <stdio.h>
#include <stdlib.h>


int main (int argc, char *argv[])
{
  if (argc != 2) {
    fprintf(stderr, "USAGE: ./day4 foo.txt\n");
    return -1;
  }

  FILE *f = fopen(argv[1], "r");
  unsigned len = 0;
  char c;

  while ((c = fgetc(f)) != EOF)
      if (c != '\n')
          ++len;
  fseek(f, 0, SEEK_SET);

  char *barcode = malloc(len * sizeof(char));
  int i = 0;
  while ((c = fgetc(f)) != EOF)
      if (c != '\n')
          barcode[i++] = c;

  for (i = 1; i <= len; ++i) { // i = potential num instructions
      if (i == len) {
          printf("%d\n", i);
          break;
      }
      int valid = 1;
      for (int j = 0; j < i; ++j) { // j = position
          char curr = '?';
          for (int k = j; k < len; k += i) {
              if (barcode[k] == '?')
                  continue;
              if (curr == '?')
                  curr = barcode[k];
              else if (curr != barcode[k]) {
                  valid = 0;
                  break;
              }
          }
          if (!valid)
              break;
      }
      if (valid) {
          printf("%d\n", i);
          break;
      }
  }
}
