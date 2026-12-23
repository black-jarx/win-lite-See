#ifndef WL_GUARDIAN_H
#define WL_GUARDIAN_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
typedef struct { uint32_t pid, parent_pid; char exe_lower[260]; } WlProcInfo;
#endif
