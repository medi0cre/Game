#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct {
    unsigned char* Start;
    unsigned char* Current;
    unsigned char* Snapshot;
    size_t Size;
} Arena;

bool ArenaInit(Arena* A, size_t Size);
void* ArenaAlloc(Arena* A, size_t Size, size_t Alignment);
bool ArenaSnapshot(Arena* A);
bool ArenaReset(Arena* A);
bool ArenaResetToSnapshot(Arena* A);
bool ArenaFree(Arena* A);
