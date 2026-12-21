#include <stdio.h>
#include <string.h>
#include <stdint.h>

#define SIMULATE_BUG 1  // Set to 0 after AI agent patches the firmware

static int current_mode = 0;

void handle_command(const char *cmd) {
    if (strcmp(cmd, "PING") == 0) {
        printf("PONG\n");
    } else if (strcmp(cmd, "READ_SENSOR") == 0) {
        printf("{\"temp_c\": 36.4, \"voltage_v\": 3.31, \"mode\": %d}\n", current_mode);
    } else if (strncmp(cmd, "SET_MODE ", 9) == 0) {
        current_mode = cmd[9] - '0';
        printf("OK MODE=%d\n", current_mode);
    } else if (strcmp(cmd, "CRASH") == 0) {
#if SIMULATE_BUG
        volatile uint32_t *bad_ptr = NULL;
        *bad_ptr = 0xDEADBEEF; // Intentional HardFault / LoadProhibited
#else
        printf("ERR: Fault protection active\n");
#endif
    } else {
        printf("ERR: Unknown command '%s'\n", cmd);
    }
}

int main(void) {
    char buf[64];
    printf("BOOT: HIL Target Ready\n");
    while (fgets(buf, sizeof(buf), stdin) != NULL) {
        buf[strcspn(buf, "\r\n")] = '\0';
        handle_command(buf);
    }
    return 0;
}
