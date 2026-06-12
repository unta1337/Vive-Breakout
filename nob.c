#define NOB_IMPLEMENTATION
#include "nob.h"

#define EXE_PATH "build/breakout"

bool build_project(void)
{
    // Create build directory
    if (!nob_mkdir_if_not_exists("build")) {
        return false;
    }

    Nob_Cmd cmd = {0};

    nob_cmd_append(&cmd, "clang", "-Wall", "-Wextra", "-std=c99", "-Iinclude");
    nob_cmd_append(&cmd, "-o", EXE_PATH, "src/main.c", "src/player.c", "src/ball.c", "src/brick.c", "src/utils.c");
    
    // Use the bundled macOS raylib in thirdparty/raylib-6.0_macos
    nob_cmd_append(&cmd, "-Ithirdparty/raylib-6.0_macos/include");
    nob_cmd_append(&cmd, "thirdparty/raylib-6.0_macos/lib/libraylib.a");
    
    // macOS Framework dependencies
    nob_cmd_append(&cmd, "-framework", "CoreVideo");
    nob_cmd_append(&cmd, "-framework", "IOKit");
    nob_cmd_append(&cmd, "-framework", "Cocoa");
    nob_cmd_append(&cmd, "-framework", "OpenGL");

    bool success = nob_cmd_run(&cmd);
    nob_cmd_free(cmd);
    return success;
}

void print_usage(const char *program_name)
{
    nob_log(NOB_INFO, "Usage: %s [subcommand]", program_name);
    nob_log(NOB_INFO, "Subcommands:");
    nob_log(NOB_INFO, "  build      Compile the project (default)");
    nob_log(NOB_INFO, "  run        Compile and run the project");
    nob_log(NOB_INFO, "  clean      Clean up build artifacts");
    nob_log(NOB_INFO, "  tags       Generate tag files using ctags");
}

int main(int argc, char **argv)
{
    NOB_GO_REBUILD_URSELF(argc, argv);

    const char *program_name = nob_shift_args(&argc, &argv);

    const char *subcommand = "build"; // Default subcommand
    if (argc > 0) {
        subcommand = nob_shift_args(&argc, &argv);
    }

    if (strcmp(subcommand, "build") == 0) {
        nob_log(NOB_INFO, "--- Building project ---");
        if (!build_project()) {
            nob_log(NOB_ERROR, "Build failed!");
            return 1;
        }
        nob_log(NOB_INFO, "Build successful!");
    } else if (strcmp(subcommand, "run") == 0) {
        nob_log(NOB_INFO, "--- Building project ---");
        if (!build_project()) {
            nob_log(NOB_ERROR, "Build failed! Skipping run.");
            return 1;
        }
        nob_log(NOB_INFO, "Build successful! Running program...");

        Nob_Cmd run_cmd = {0};
        nob_cmd_append(&run_cmd, EXE_PATH);
        // Forward remaining CLI arguments to the target binary
        for (int i = 0; i < argc; ++i) {
            nob_cmd_append(&run_cmd, argv[i]);
        }

        if (!nob_cmd_run(&run_cmd)) {
            nob_log(NOB_ERROR, "Failed to run program.");
            nob_cmd_free(run_cmd);
            return 1;
        }
        nob_cmd_free(run_cmd);
    } else if (strcmp(subcommand, "clean") == 0) {
        nob_log(NOB_INFO, "--- Cleaning build directory ---");
        nob_delete_file(EXE_PATH);
        nob_delete_file("build");
        nob_log(NOB_INFO, "Clean complete.");
    } else if (strcmp(subcommand, "tags") == 0) {
        nob_log(NOB_INFO, "--- Generating tag files ---");
        Nob_Cmd tags_cmd = {0};
        // TODO: Make it just `ctags` and not the full path.
        nob_cmd_append(&tags_cmd, "/opt/homebrew/Cellar/universal-ctags/6.2.1/bin/ctags", "-R", "src", "include", "thirdparty/raylib-6.0_macos/include");
        if (!nob_cmd_run(&tags_cmd)) {
            nob_log(NOB_ERROR, "Failed to run ctags. Make sure universal-ctags is installed.");
            nob_cmd_free(tags_cmd);
            return 1;
        }
        nob_cmd_free(tags_cmd);
        nob_log(NOB_INFO, "Tags generated successfully!");
    } else {
        nob_log(NOB_ERROR, "Unknown subcommand: %s", subcommand);
        print_usage(program_name);
        return 1;
    }

    return 0;
}
