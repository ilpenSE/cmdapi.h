#ifndef CMDAPI_H
#define CMDAPI_H

#ifdef __cplusplus
  #define CMDAPIDEF extern "C"
#else
  #define CMDAPIDEF extern
#endif

#include <stddef.h>

/*
  Command API
    TODO: For commands: HashTable(const char* commandName, Command cmd)
*/

#define MAX_COMMAND_COUNT 16
typedef bool (*cmd_exec_t)(int argc, char** argv);

typedef struct {
  const char* name;
  const char* description;
  const char* usage;
  cmd_exec_t executor;
} Command;

typedef struct {
  size_t count;
  Command items[MAX_COMMAND_COUNT];
} Commands;

#define cmd_is_valid(cmd) (cmd.name != NULL)

CMDAPIDEF Command cmd_get_by_name(const char* name);
CMDAPIDEF void cmd_register(Command cmd);
CMDAPIDEF Commands* cmd_get_cmds();
CMDAPIDEF size_t cmd_get_cmds_count();

// Not Used in implementation and usage
CMDAPIDEF const char* cmd_shift_args(int* argc, char*** argv);

#ifdef CMDAPI_IMPLEMENTATION

#include <string.h>

static Commands _cmd_commands = {0};

Command cmd_get_by_name(const char* name) {
  Command found = {0};
  for (size_t i = 0; i < _cmd_commands.count; i++) {
    if (strcmp(_cmd_commands.items[i].name, name) == 0) found = _cmd_commands.items[i];
  }
  return found;
}

void cmd_register(Command cmd) {
  _cmd_commands.items[_cmd_commands.count++] = cmd;
}

Commands* cmd_get_cmds() { return &_cmd_commands; }
size_t cmd_get_cmds_count() { return _cmd_commands.count; }

const char* cmd_shift_args(int* argc, char*** argv) {
  if (*argc < 1) return NULL;
  *argc -= 1;
  return *(*argv)++;
}

#endif // CMDAPI_IMPLEMENTATION

#endif // CMDAPI_H
