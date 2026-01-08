#define NOB_IMPLEMENTATION
#include "build/deps/nob/nob.h"
// #define SCLIP_IMPL
// #include "project-build.h"
#include <dirent.h>
#include <errno.h>

static inline bool file_exists(const char *path)
{
    return access(path, F_OK) == 0;
}

static inline bool dir_exists(const char *path)
{
    DIR *dir = opendir(path);
    if (dir) {
        closedir(dir);
        return true;
    } else if (ENOENT == errno) {
        return false;
    } else {
        return false;
    }
}

int main(int argc, char **argv)
{
    NOB_GO_REBUILD_URSELF(argc, argv);
    Nob_Cmd cmd = { 0 };
    nob_cmd_append(&cmd, "cc", "-Wall", "-Wextra", "-Wpedantic", "-std=c11", "-o", "build/spara", "src/main.c");
    if (!nob_cmd_run(&cmd)) return EXIT_FAILURE;
    return EXIT_SUCCESS;
}
