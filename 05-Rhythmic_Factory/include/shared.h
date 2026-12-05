#ifndef SHARED_H
#define SHARED_H

#include <inttypes.h>
#include <stdbool.h>

#define LENGTH 100000
#define STR_LENGTH 20
#define DUMMY 0

// ******************************************************************************

// Source - https://stackoverflow.com/a/3599170
// Posted by mtvec, modified by community. See post 'Timeline' for change history
// Retrieved 2026-12-05, License - CC BY-SA 3.0

#define UNUSED(x) (void)(x)

// ******************************************************************************

typedef struct counter_t {
  uint64_t number;
  uint8_t operations;
} counter_t;

typedef struct function_t {
  uint64_t (*apply)(uint64_t, uint64_t, uint64_t);
  uint64_t param1;
  uint64_t param2;
} function_t;

bool isPresent(counter_t *counters, uint32_t index, uint64_t operand);
function_t processCommand(char *command, uint8_t length);

#endif
