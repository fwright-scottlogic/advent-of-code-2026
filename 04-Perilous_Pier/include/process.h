#ifndef PROCESS_H
#define PROCESS_H

#include <inttypes.h>
#include <stdio.h>
#include <stdbool.h>

#define LENGTH 50000

typedef struct String {
  char *string;
  uint32_t length;
} String;

int parse(bool breakOnNewline);

#endif
