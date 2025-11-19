#include "utils.h"
#include <stdio.h>
#include <time.h>

// Print data in hexadecimal format
void print_hex(unsigned char* data, int length) {
    for (int i = 0; i < length; i++) {
        printf("%02x", data[i]);
    }
}

// Convert timestamp to string
void get_timestamp_string(time_t timestamp, char* buffer, int size) {
    struct tm* timeinfo = localtime(&timestamp);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", timeinfo);
}

// Get current timestamp
uint64_t get_current_timestamp() {
    return (uint64_t)time(NULL);
}
