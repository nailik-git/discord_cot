#define NOB_IMPLEMENTATION
#include "nob.h"

int main(int argc, char** argv) {
  NOB_GO_REBUILD_URSELF(argc, argv);
  Nob_Cmd cmd = {0};

  if(!nob_mkdir_if_not_exists("build")) return 1;
  
  const char src[] = "./src/nutte.c";
  const char out[] = "./build/nutte";
  if(nob_needs_rebuild1(out, src)) {
    nob_cmd_append(&cmd, "clang");
    nob_cmd_append(&cmd, src, "-o", out);
    nob_cmd_append(&cmd, "-g", "-Wall", "-Wextra", "-DCCORD_SIGINTCATCH");
    nob_cmd_append(&cmd, "-pthread", "-ldiscord", "-lcurl");
    nob_log(NOB_INFO, "building nutte...");
    if(!nob_cmd_run_sync_and_reset(&cmd)) return 1;
  }

  nob_shift_args(&argc, &argv);
  while(argc) {
    if(strcmp(argv[0], "run") == 0) {
      nob_cmd_append(&cmd, "build/nutte");
      nob_log(NOB_INFO, "starting nutte...");
      if(!nob_cmd_run_sync_and_reset(&cmd)) return 1;
    } else {
      nob_log(NOB_ERROR, "invalid command '%s'", argv[0]);
      nob_log(NOB_INFO, "usage: ./nob (run)");
      return 1;
    }

    nob_shift_args(&argc, &argv);
  }
  return 0;
}
