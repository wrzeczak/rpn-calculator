// nob.c
#define NOB_IMPLEMENTATION
#define NOB_NO_ECHO
#include "nob.h"

#define REPL_EXEC "wcalcrepl"
#define CMD_EXEC "wcalc"

int main(int argc, char **argv)
{
    NOB_GO_REBUILD_URSELF(argc, argv);
    Nob_Cmd repl_cmd = { 0 };
    nob_cmd_append(&repl_cmd, "gcc", "-Wall", "-Wextra", "-std=c23", "-g", "-DDEBUG", "-o", REPL_EXEC, "repl_main.c");
    if(!nob_cmd_run(&repl_cmd)) return 1;

    Nob_Cmd cmd_cmd = { 0 };
    nob_cmd_append(&cmd_cmd, "gcc", "-Wall", "-Wextra", "-std=c23", "-g", "-DDEBUG", "-o", CMD_EXEC, "cmd_main.c");
    if(!nob_cmd_run(&cmd_cmd)) return 1;

    return 0;
}