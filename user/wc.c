#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

char buf[512];

int
wc(int fd, int *lines, int *words, int *chars, int *longest)
{
  int i, n, current, inword;

  *lines = *words = *chars = *longest = 0;
  current = 0;
  inword = 0;

  while ((n = read(fd, buf, sizeof(buf))) > 0) {
    for (i = 0; i < n; i++) {
      (*chars)++;

      if (buf[i] == '\n') {
        (*lines)++;
        if (current > *longest)
          *longest = current;
        current = 0;
      } else {
        current++;
      }

      if (strchr(" \r\t\n\v", buf[i])) {
        inword = 0;
      } else if (!inword) {
        (*words)++;
        inword = 1;
      }
    }
  }

  if (current > *longest)
    *longest = current;

  return n < 0 ? -1 : 0;
}

int
main(int argc, char *argv[])
{
  int fd, i, j;
  int show_l, show_w, show_c, show_L;
  int lines, words, chars, longest;
  int total_l, total_w, total_c, total_L;
  int files, flags;

  show_l = show_w = show_c = show_L = 0;
  flags = 0;
  files = 0;

  if (argc == 2 && strcmp(argv[1], "?") == 0) {
    printf("Usage: wc [-lwcL] [file ...]\n");
    exit(0);
  }

  for (i = 1; i < argc; i++) {
    if (argv[i][0] == '-') {
      flags = 1;
      if (argv[i][1] == 0) {
        printf("wc: invalid flag\n");
        exit(1);
      }

      for (j = 1; argv[i][j] != 0; j++) {
        if (argv[i][j] == 'l')
          show_l = 1;
        else if (argv[i][j] == 'w')
          show_w = 1;
        else if (argv[i][j] == 'c')
          show_c = 1;
        else if (argv[i][j] == 'L')
          show_L = 1;
        else {
          printf("wc: invalid option -%c\n", argv[i][j]);
          exit(1);
        }
      }
    } else {
      files++;
    }
  }

  if (!flags)
    show_l = show_w = show_c = 1;

  if (files == 0 && argc > 1) {
    printf("wc: no input files\n");
    exit(1);
  }

  total_l = total_w = total_c = total_L = 0;

  for (i = 1; i < argc; i++) {
    if (argv[i][0] == '-')
      continue;

    if ((fd = open(argv[i], O_RDONLY)) < 0) {
      printf("wc: cannot open %s\n", argv[i]);
      continue;
    }

    if (wc(fd, &lines, &words, &chars, &longest) < 0) {
      printf("wc: read error in %s\n", argv[i]);
      close(fd);
      continue;
    }

    close(fd);

    total_l += lines;
    total_w += words;
    total_c += chars;

    if (longest > total_L)
      total_L = longest;

    if (show_l)
      printf("%d ", lines);
    if (show_w)
      printf("%d ", words);
    if (show_c)
      printf("%d ", chars);
    if (show_L)
      printf("%d ", longest);

    printf("%s\n", argv[i]);
  }

  if (files > 1) {
    if (show_l)
      printf("%d ", total_l);
    if (show_w)
      printf("%d ", total_w);
    if (show_c)
      printf("%d ", total_c);
    if (show_L)
      printf("%d ", total_L);

    printf("total\n");
  }

  exit(0);
}
