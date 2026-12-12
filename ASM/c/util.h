#ifndef UTIL_H
#define UTIL_H

#include <n64.h>

/*
    Time to Frame Conversion Macros
*/
#define OOT_FRAME_RATE  20
#define SECONDS_TO_FRAMES(s)    (s * OOT_FRAME_RATE)
#define MINUTES_TO_FRAMES(m)    (m * 60 * OOT_FRAME_RATE)

#define array_size(a) (sizeof(a) / sizeof(a[0]))

void heap_init();
void* heap_alloc(int bytes);

typedef struct {
    uint8_t* buf;
    uint32_t vrom_start;
    uint32_t size;
} file_t;

typedef void (*read_file_fn)(void* mem_addr, uint32_t vrom_addr,
        uint32_t size);
#define read_file ((read_file_fn)0x80000DF0)

void file_init(file_t* file);
void* resolve_overlay_addr(void* addr, uint16_t overlay_id);
void* memset(void* dest, int val, size_t len);//Added this because of compilation error

#endif
