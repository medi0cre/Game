#include <Arena.h>

#define ArenaMax 268435456 // 256 Megabytes

bool ArenaInit(Arena* A, size_t Size)
{
    if (!A)
    {
        fprintf(stderr, "Null arena cannot be initialized\n");
        return false;
    }

    if (Size > ArenaMax)
    {
        fprintf(stderr, "Requested arena size is too big\n");
        return false;
    }

    A->Start = (unsigned char*)calloc(1, Size);
    if (!A->Start)
    {
        fprintf(stderr, "Failed to initialize arena\n");
        return false;
    }

    A->Current = A->Start;
    A->Snapshot = A->Start;
    A->Size = Size;
    return true;
}

void* ArenaAlloc(Arena* A, size_t Size, size_t Alignment)
{
    if (!A || !A->Start)
    {
        fprintf(stderr, "Null arena\n");
        return NULL;
    }

    if (Alignment == 0 || (Alignment & (Alignment - 1)) != 0)
    {
        fprintf(stderr, "Alignment must be a non-zero power of two\n");
        return NULL;
    }

    if (Size > A->Size)
    {
        fprintf(stderr, "Requested allocation was too big\n");
        return NULL;
    }

    size_t Mask = Alignment - 1;
    uintptr_t Current = (uintptr_t)A->Current;
    unsigned char* AlignedMemory = (unsigned char*) ((Current + Mask) & ~Mask);

    if (AlignedMemory > A->Start + A->Size - Size)
    {
        fprintf(stderr, "Arena out of memory\n");
        return NULL;
    }

    A->Current = AlignedMemory + Size;
    return (void*)AlignedMemory;
}

bool ArenaSnapshot(Arena* A)
{
    if (!A || !A->Start)
    {
        fprintf(stderr, "Null arena\n");
        return false;
    }

    A->Snapshot = A->Current;
    return true;
}

bool ArenaReset(Arena* A)
{
    if (!A || !A->Start)
    {
        fprintf(stderr, "Null arena\n");
        return false;
    }

    A->Current = A->Start;
    return true;
}

bool ArenaResetToSnapshot(Arena* A)
{
    if (!A || !A->Start)
    {
        fprintf(stderr, "Null arena\n");
        return false;
    }

    A->Current = A->Snapshot;
    return true;
}

bool ArenaFree(Arena* A)
{
    if (!A || !A->Start)
    {
        fprintf(stderr, "Null arena\n");
        return false;
    }

    free(A->Start);
    A->Start = NULL;
    A->Current = NULL;
    A->Snapshot = NULL;
    A->Size = 0;
    return true;
}
