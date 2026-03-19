#ifndef S21_GREP_H
#define S21_GREP_H

#include <getopt.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Структура для хранения флагов
typedef struct {
  char *pattern;     // шаблон поиска
  int ignore_case;   // -i
  int invert_match;  // -v
  int count_only;    // -c
  int files_only;    // -l
  int line_numbers;  // -n
  int no_filename;   // -h
} GrepOptions;

// Прототип функции обработки файла
void process_file(const char *filename, GrepOptions *opts, regex_t *regex,
                  int need_print_filename);

#endif
