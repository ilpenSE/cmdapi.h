#include <stdio.h>
#define COMMANDS_IMPLEMENTATION
#include "commands.h"

#define give_error(fmt, ...) fprintf(stderr, "ERROR: " fmt "\n", ##__VA_ARGS__)

void print_usage(const char* program) {
  printf("Usage:\n");
  Commands* cmds = cmd_get_cmds();
  for (size_t i = 0; i < cmds->count; i++) {
    Command cmd = cmds->items[i];
    printf("  %s %s %s - %s\n", program, cmd.name, cmd.usage, cmd.description);
  }
}

bool help_handler(int argc, char** argv) {
  if (argc < 3) {
    print_usage(argv[0]);
  } else {
    Command cmd = cmd_get_by_name(argv[2]);
    if (!cmd_is_valid(cmd)) {
      give_error("Unkown command: %s", argv[2]);
      return false;
    }
    printf("%s command\n", cmd.name);
    printf("  Description: %s\n", cmd.description);
    printf("  Usage: %s %s %s\n", argv[0], cmd.name, cmd.usage);
  }
  return true;
}

bool hello_handler(int argc, char** argv) {
  // program hello <1>
  if (argc < 3) {
    printf("Hello, World!\n");
  } else {
    printf("Hello, %s!\n", argv[2]);
  }
  return true;
}

int main(int argc, char** argv) {
  const char* program = argv[0];
  cmd_register((Command){
      .name="help", .description="Shows all the commands",
      .usage="[command_name]", .executor=help_handler
    });
  cmd_register((Command){
      .name="hello", .description="Hellos you or world",
      .usage="[name]", .executor=hello_handler
    });

  if (argc < 2) {
    give_error("No command was provided.");
    return 1;
  }
  const char* command_str = argv[1];
  Command cmd = cmd_get_by_name(command_str);
  if (!cmd_is_valid(cmd)) {
    give_error("Unkown command: %s", command_str);
    print_usage(program);
    return 1;
  }
  cmd.executor(argc, argv);

  return 0;
}
