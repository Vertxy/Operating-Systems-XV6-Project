#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"

void
find(char *path, char *target)
{
  char buf[512], *p;
  int fd;
  struct dirent de;
  struct stat st;

  if ((fd = open(path, O_RDONLY)) < 0) {
    return;
  }

  if (fstat(fd, &st) < 0) {
    close(fd);
    return;
  }

  if (st.type == T_FILE) {
    close(fd);
    return;
  }

  if (st.type != T_DIR) {
    close(fd);
    return;
  }

  if (strlen(path) + 1 + DIRSIZ + 1 > sizeof(buf)) {
    close(fd);
    return;
  }

  strcpy(buf, path);
  p = buf + strlen(buf);
  *p++ = '/';

  while (read(fd, &de, sizeof(de)) == sizeof(de)) {
    if (de.inum == 0)
      continue;

    if (strcmp(de.name, ".") == 0 || strcmp(de.name, "..") == 0)
      continue;

    memmove(p, de.name, DIRSIZ);
    p[DIRSIZ] = 0;

    if (stat(buf, &st) < 0)
      continue;

    if (strcmp(de.name, target) == 0)
      printf("%s\n", buf);

    if (st.type == T_DIR)
      find(buf, target);
  }

  close(fd);
}

int
main(int argc, char *argv[])
{
  if (argc == 2 && strcmp(argv[1], "?") == 0) {
    printf("Usage: find <starting-directory> <filename>\n");
    exit(0);
  }

  if (argc != 3) {
    printf("Usage: find <starting-directory> <filename>\n");
    exit(1);
  }

  find(argv[1], argv[2]);

  exit(0);
}
