#ifndef S21_CAT_H
#define S21_CAT_H

#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int number_nonblank;  // -b
  int show_ends;        // -e
  int number;           // -n
  int squeeze_blank;    // -s
  int show_tabs;        // -t
} cat_options_t;

void init_options(cat_options_t *opts);
int parse_options(int argc, char *argv[], cat_options_t *opts, char ***files);
void process_file(const char *filename, const cat_options_t *opts);
void print_line(const char *line, size_t len, int line_num,
                const cat_options_t *opts);

#endif
