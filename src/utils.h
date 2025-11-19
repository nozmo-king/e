#ifndef UTILS_H
#define UTILS_H

#include <stdint.h>
#include <time.h>

// Utility functions
void print_hex(unsigned char* data, int length);
void get_timestamp_string(time_t timestamp, char* buffer, int size);
uint64_t get_current_timestamp();

#endif
