#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Minimal test for PS1 detection logic
typedef enum {
    GAME_FORMAT_USBLD = 0,
    GAME_FORMAT_OLD_ISO,
    GAME_FORMAT_ISO,
    GAME_FORMAT_PS1
} GAME_FORMAT;

// Simplified PS1 detection function
int isPS1Game(const char *path) {
    // Check for PS1 game IDs in path
    if (strstr(path, "SLUS_") || strstr(path, "SLES_") ||
        strstr(path, "SCUS_") || strstr(path, "SCES_") ||
        strstr(path, "SLPM_") || strstr(path, "SLPS_") ||
        strstr(path, "SCPM_") || strstr(path, "SCPS_")) {
        return 1;
    }
    return 0;
}

// Test function
int main() {
    printf("Testing PS1 detection logic:\n");

    // Test cases
    const char* test_paths[] = {
        "/path/to/SLUS_123.45.Game.iso",
        "/path/to/SLES_456.78.European.iso",
        "/path/to/SCUS_789.01.USA.iso",
        "/path/to/SLPS_012.34.Japan.iso",
        "/path/to/Some_PS2_Game.iso",
        "/path/to/AnotherGame.iso"
    };

    for (int i = 0; i < sizeof(test_paths)/sizeof(test_paths[0]); i++) {
        int is_ps1 = isPS1Game(test_paths[i]);
        printf("Path: %s -> PS1: %s\n", test_paths[i], is_ps1 ? "YES" : "NO");
    }

    printf("\nPS1 detection test completed.\n");
    return 0;
}