#include "s21_grep.h"

// Обрабатывает один файл: читает строки, ищет совпадения
void process_file(const char *filename, GrepOptions *opts, regex_t *regex,
                  int need_print_filename) {
  FILE *file = fopen(filename, "r");
  if (!file) {
    fprintf(stderr, "s21_grep: %s: No such file or directory\n", filename);
    return;
  }

  char line[4096];  // буфер для строки
  int line_num = 0;
  int match_count = 0;
  int file_has_match = 0;

  while (fgets(line, sizeof(line), file)) {
    line_num++;
    // Убираем символ новой строки
    size_t len = strlen(line);
    if (len > 0 && line[len - 1] == '\n') {
      line[len - 1] = '\0';
    }

    // Проверяем совпадение
    int is_match = (regexec(regex, line, 0, NULL, 0) == 0);
    if (opts->invert_match) {
      is_match = !is_match;
    }

    if (is_match) {
      match_count++;
      file_has_match = 1;

      // Выводим строку, если не -c и не -l
      if (!opts->count_only && !opts->files_only) {
        if (need_print_filename) {
          printf("%s:", filename);
        }
        if (opts->line_numbers) {
          printf("%d:", line_num);
        }
        printf("%s\n", line);
      }
    }
  }

  // Если -c: выводим количество совпадений
  if (opts->count_only) {
    if (need_print_filename) {
      printf("%s:", filename);
    }
    printf("%d\n", match_count);
  }

  // Если -l: выводим имя файла, если было хотя бы одно совпадение
  if (opts->files_only && file_has_match) {
    printf("%s\n", filename);
  }

  fclose(file);
}

// Главная функция
int main(int argc, char *argv[]) {
  GrepOptions opts = {0};  // инициализируем нулями
  int opt;

  // Парсим флаги
  while ((opt = getopt(argc, argv, "e:ivclnh")) != -1) {
    switch (opt) {
      case 'e':
        opts.pattern = optarg;
        break;
      case 'i':
        opts.ignore_case = 1;
        break;
      case 'v':
        opts.invert_match = 1;
        break;
      case 'c':
        opts.count_only = 1;
        break;
      case 'l':
        opts.files_only = 1;
        break;
      case 'n':
        opts.line_numbers = 1;
        break;
      case 'h':
        opts.no_filename = 1;
        break;
      default:
        fprintf(stderr,
                "usage: s21_grep [-e pattern] [-ivclnh] pattern [file...]\n");
        return 1;
    }
  }

  // Если -e не было, шаблон — первый аргумент после флагов
  if (opts.pattern == NULL) {
    if (optind >= argc) {
      fprintf(stderr, "s21_grep: no pattern\n");
      return 1;
    }
    opts.pattern = argv[optind++];
  }

  // Остальные аргументы — файлы
  char **files = &argv[optind];
  if (files[0] == NULL) {
    fprintf(stderr, "s21_grep: no input files\n");
    return 1;
  }

  // Определяем, нужно ли выводить имя файла
  int file_count = 0;
  while (files[file_count]) file_count++;
  int need_print_filename = (file_count > 1) && (!opts.no_filename);

  // Компилируем регулярное выражение
  regex_t regex;
  int cflags = opts.ignore_case ? REG_ICASE : 0;
  if (regcomp(&regex, opts.pattern, cflags) != 0) {
    fprintf(stderr, "s21_grep: invalid regex\n");
    return 1;
  }

  // Обрабатываем каждый файл
  for (int i = 0; files[i]; i++) {
    process_file(files[i], &opts, &regex, need_print_filename);
  }

  // Освобождаем регулярное выражение
  regfree(&regex);

  return 0;
}
