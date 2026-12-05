#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <Utils.h>

void Enforce(bool Condition, const char* Message)
{
    if (Condition) { return; }
    TraceLog(LOG_FATAL, Message);
    exit(EXIT_FAILURE);
}

void PrintEnumString(const char* FileName)
{
    FILE* File = fopen(FileName, "r");
    Enforce(File, "Failed to open file");

    const int MaxLength = 1024;
    char Line[MaxLength];

    printf("static const char* ReplaceName[] = {\n");

    while (fgets(Line, MaxLength, File))
    {
        int Index = 0;

        while (Line[Index] != ' '
            && Line[Index] != '\r'
            && Line[Index] != '\t'
            && Line[Index] != '\n'
            && Line[Index] != ',') { Index++; }

        printf("    \"%.*s\",\n", Index, Line);
    }

    printf("};\n");

    fclose(File);
}

void PrintAnimationLoad(const char* FileName)
{
    FILE* File = fopen(FileName, "r");
    Enforce(File, "Failed to open file");

    const int MaxLength = 1024;
    char Line[MaxLength];

    while (fgets(Line, MaxLength, File))
    {
        int Index = 0;

        while (Line[Index] != ' '
            && Line[Index] != '\r'
            && Line[Index] != '\t'
            && Line[Index] != '\n'
            && Line[Index] != ',') { Index++; }

        printf("LoadAnimationMetadata(AssetPath \"%.*s\", , );\n", Index, Line);
    }

    fclose(File);
}

void PrintDebugString(const char* FileName)
{
    FILE* File = fopen(FileName, "r");
    Enforce(File, "Failed to open file");

    const int MaxLength = 1024;
    char Line[MaxLength];

    printf("printf(\n");

    while (fgets(Line, MaxLength, File))
    {
        int Index = 0;

        while (Line[Index] != '\r'
            && Line[Index] != '\n') { Index++; }

        printf("    \"%.*s\\n\"\n", Index, Line);
    }

    printf(");\n");

    fclose(File);
}
