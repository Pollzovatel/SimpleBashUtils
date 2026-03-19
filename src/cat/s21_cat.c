#include "s21_cat.h"

void init_options(cat_options_t *opts) {
  opts->number_nonblank = 0;
  opts->show_ends = 0;
  opts->number = 0;
  opts->squeeze_blank = 0;
  opts->show_tabs = 0;
}

int parse_options(int argc, char *argv[], cat_options_t *opts, char ***files) {
  static struct option long_options[] = {
      {"number-nonblank", no_argument, 0, 'b'},
      {"number", no_argument, 0, 'n'},
      {"squeeze-blank", no_argument, 0, 's'},
      {0, 0, 0, 0}};

  int opt;
  while ((opt = getopt_long(argc, argv, "benst", long_options, NULL)) != -1) {
    switch (opt) {
      case 'b':
        opts->number_nonblank = 1;
        break;
      case 'e':
        opts->show_ends = 1;
        opts->show_tabs = 1;
        break;
      case 'n':
        opts->number = 1;
        break;
      case 's':
        opts->squeeze_blank = 1;
        break;
      case 't':
        opts->show_tabs = 1;
        break;
      default:
        return 1;
    }
  }

  *files = argv + optind;
  return 0;
}

void process_file(const char *filename, const cat_options_t *opts) {
  FILE *file = (strcmp(filename, "-") == 0) ? stdin : fopen(filename, "r");
  if (!file) {
    perror(filename);
    return;
  }

  char line[4096];
  int line_num = 1;
  int prev_empty = 0;

  while (fgets(line, sizeof(line), file)) {
    size_t len = strlen(line);

    // Обработка пустых строк для -s
    if (opts->squeeze_blank) {
      int is_empty = (len == 1 && line[0] == '\n');
      if (is_empty && prev_empty) continue;
      prev_empty = is_empty;
    }

    // Нумерация только непустых строк (-b)
    if (opts->number_nonblank) {
      if (!(len == 1 && line[0] == '\n')) {
        print_line(line, len, line_num++, opts);
      } else {
        print_line(line, len, 0, opts);
      }
    }
    // Обычная нумерация (-n)
    else if (opts->number) {
      print_line(line, len, line_num++, opts);
    } else {
      print_line(line, len, 0, opts);
    }
  }

  if (file != stdin) fclose(file);
}

void print_line(const char *line, size_t len, int line_num,
                const cat_options_t *opts) {
  if (line_num > 0) printf("%6d ", line_num);

  for (size_t i = 0; i < len; i++) {
    char c = line[i];
    if (c == '\t' && opts->show_tabs) {
      printf("^I");
    } else if (c == '\n' && opts->show_ends) {
      printf("$\n");
    } else {
      putchar(c);
    }
  }
}

int main(int argc, char *argv[]) {
  cat_options_t opts;
  init_options(&opts);
  char **files;

  if (parse_options(argc, argv, &opts, &files)) {
    fprintf(stderr, "Usage: s21_cat [OPTION]... [FILE]...\n");
    return 1;
  }

  if (*files == NULL) {
    process_file("-", &opts);  // stdin
  } else {
    for (char **f = files; *f; f++) {
      process_file(*f, &opts);
    }
  }

  return 0;
}
