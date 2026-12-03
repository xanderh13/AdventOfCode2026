#include <stdio.h>
#include <stdlib.h>


int main (int argc, char *argv[])
{
  if (argc != 2) {
    fprintf(stderr, "USAGE: ./day3 foo.txt\n");
    return -1;
  }

  FILE *f = fopen(argv[1], "r");
  int width = 0, height = 0;
  char c;

  while (fscanf(f, "%c", &c) != EOF) {
      if (c == '\n')
          ++height;
      if (height == 0)
          ++width;
  }
  rewind(f);

  int *arr = calloc(height * width, sizeof(int)); // contiguous 2d array
  if (arr == NULL)
      fprintf(stderr, "calloc() failed\n");

  int i = 0;
  while (fscanf(f, "%c", &c) != EOF) {
      if (c == '#')
          arr[i] = 1;
      if (c != '\n')
          ++i;
  }

  long squares = 0;
  for (i = 0; i < height-1; ++i) {
      for (int j = 0; j < width - 1; ++j) {
          if (arr[i * width + j]) { // check first corner
              for (int k = i; k < height; ++k) {
                  for (int l = j+1; l < width; ++l) {
                      if (arr[k * width + l]) { // check second corner
                          int x = l - j;
                          int y = k - i;
                          // check other corners (if valid coordinates)
                          if (i+x<height && j-y>=0 && arr[(i + x) * width + (j - y)] &&
                              k+x<height && l-y>=0 && arr[(k + x) * width + (l - y)]) {
                              ++squares;
                              // printf("(%d, %d)-(%d, %d)\n", i, j, k+x, l-y);
                          }
                      }
                  }
              }
          }
      }
  }
  printf("%ld\n", squares);
}

