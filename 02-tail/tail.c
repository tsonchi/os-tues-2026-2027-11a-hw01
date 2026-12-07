
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
 
#define LINES 10
 
const char *program;
 
void print_error(const char *action, const char *name, const char *extra) {
  int saved_errno = errno;
  fprintf(stderr, "%s: %s '%s'%s: ", program, action, name, extra);
  errno = saved_errno;
  perror("");
}
 
int write_all(const char *text, int size) {
  if (write(STDOUT_FILENO, text, size) == -1) {
    print_error("error writing", "standard output", "");
    return -1;
  }
  return 0;
}
 
int tail_file(int fd, const char *name) {
  char c;
 
  if (read(fd, &c, 1) == -1) {
    print_error("error reading", name, "");
    return -1;
  }
 
  long size = lseek(fd, 0, SEEK_END);
  if (size == -1) {
    print_error("error reading", name, "");
    return -1;
  }
 
  long start = 0;
  int newlines = 0;
  for (long pos = size - 1; pos >= 0; pos--) {
    if (lseek(fd, pos, SEEK_SET) == -1 || read(fd, &c, 1) == -1) {
      print_error("error reading", name, "");
      return -1;
    }
    if (c == '\n' && pos != size - 1) {
      newlines++;
      if (newlines == LINES) {
        start = pos + 1;
        break;
      }
    }
  }
 
  if (lseek(fd, start, SEEK_SET) == -1) {
    print_error("error reading", name, "");
    return -1;
  }
 
  char buf[1024];
  int bytes_read;
  do {
    bytes_read = read(fd, buf, sizeof(buf));
    if (bytes_read == -1) {
      print_error("error reading", name, "");
      return -1;
    }
    if (bytes_read > 0 && write_all(buf, bytes_read) == -1) {
      return -1;
    }
  } while (bytes_read > 0);
 
  return 0;
}
 
int main(int argc, char const *argv[]) {
  program = argv[0];
  int return_value = 0;
  int printed_before = 0;
 
  for (int i = 1; i < argc; i++) {
    int fd = open(argv[i], O_RDONLY);
    if (fd == -1) {
      print_error("cannot open", argv[i], " for reading");
      return_value = 1;
      continue;
    }
 
    if (argc > 2) {
      if (printed_before) {
        write_all("\n", 1);
      }
      write_all("==> ", 4);
      write_all(argv[i], strlen(argv[i]));
      write_all(" <==\n", 5);
      printed_before = 1;
    }
 
    if (tail_file(fd, argv[i]) == -1) {
      return_value = 1;
    }
 
    if (close(fd) == -1) {
      print_error("error closing", argv[i], "");
      return_value = 1;
    }
  }
 
  return return_value;
}