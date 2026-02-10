// nob.c
#define NOB_IMPLEMENTATION
#define NOB_NO_ECHO
#include "nob.h"

Nob_Cmd build_file(const char * file, const char * exec) {
    Nob_Cmd cmd = { 0 };
    nob_cmd_append(&cmd, "gcc", "-Wall", "-Wextra", "-std=c23", "-g", "-DDEBUG", "-o", exec, file);
    return cmd;
}

int main(int argc, char **argv)
{
    NOB_GO_REBUILD_URSELF(argc, argv);

    nob_log(NOB_INFO, "Building repl...");
    Nob_Cmd repl_cmd = build_file("repl.c", "wcalc_repl");
    if(!nob_cmd_run(&repl_cmd)) return 1;

    nob_log(NOB_INFO, "Building cmd...");
    Nob_Cmd cmd_cmd = build_file("cmd.c", "wcalc");
    if(!nob_cmd_run(&cmd_cmd)) return 1;

    nob_log(NOB_INFO, "Building test...");
    Nob_Cmd test_cmd = build_file("test.c", "wcalc_test");
    if(!nob_cmd_run(&test_cmd)) return 1;

    return 0;
}