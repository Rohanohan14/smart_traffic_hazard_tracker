/*
 * Smart Traffic Pothole & Hazard Tracker
 * Module 5: Dynamic Memory Allocation and File Handling
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int  id;
    char type[20];
    char road[30];
    int  severity;
} Hazard;

/* Reads one full line (spaces allowed); exits cleanly if input ends. */
void readLine(const char *prompt, char *buf, int size)
{
    int c;
    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) {
        printf("\nInput ended. Exiting.\n");
        exit(1);
    }
    if (strchr(buf, '\n') == NULL) {            /* line too long: discard rest */
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

/* Reads a non-empty text field (spaces allowed) into dest. */
void readText(const char *prompt, char *dest, int size)
{
    char line[100], *p;
    int i;
    do {
        readLine(prompt, line, sizeof line);
        p = line;
        while (*p == ' ')
            p++;                                 /* skip leading spaces */
        if (*p == '\0')
            printf("  Field cannot be empty!\n");
    } while (*p == '\0');
    strncpy(dest, p, size - 1);
    dest[size - 1] = '\0';
    for (i = 0; dest[i] != '\0'; i++)            /* '|' is the file separator */
        if (dest[i] == '|')
            dest[i] = '-';
}

/* Reads an integer between min and max; repeats until valid. */
int readInt(const char *prompt, int min, int max)
{
    char line[50], *end;
    long v;
    for (;;) {
        readLine(prompt, line, sizeof line);
        v = strtol(line, &end, 10);
        if (end != line && *end == '\0' && v >= min && v <= max)
            return (int)v;
        printf("  Invalid! Enter a number from %d to %d.\n", min, max);
    }
}

/* Reads one hazard record from the keyboard. */
void readHazard(Hazard *h, int id)
{
    char label[40];
    h->id = id;
    sprintf(label, "Hazard %d type: ", id);
    readText(label, h->type, sizeof h->type);
    readText("  Road: ", h->road, sizeof h->road);
    h->severity = readInt("  Severity (1-5): ", 1, 5);
}

/* Returns file size in bytes without losing the current position. */
long fileSize(FILE *fp)
{
    long pos = ftell(fp), size;
    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    fseek(fp, pos, SEEK_SET);
    return size;
}

int main(void)
{
    Hazard *list, *tmp, one;
    int *count;
    int n, extra, total, i, k;
    long textSize, binSize;
    char prompt[80];
    FILE *fp;

    printf("=== Module 5: Dynamic Memory and File Handling ===\n\n");

    /* malloc: allocate memory for n records */
    n = readInt("How many hazards to enter now (1-10)? ", 1, 10);
    list = (Hazard *)malloc(n * sizeof(Hazard));
    if (list == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }
    for (i = 0; i < n; i++)
        readHazard(&list[i], i + 1);

    /* realloc: grow the array to add more records */
    extra = readInt("\nHow many more hazards to add (0-10, 0 to skip)? ", 0, 10);
    if (extra > 0) {
        tmp = (Hazard *)realloc(list, (n + extra) * sizeof(Hazard));
        if (tmp == NULL) {
            printf("Memory reallocation failed.\n");
            free(list);
            return 1;
        }
        list = tmp;
        for (i = n; i < n + extra; i++)
            readHazard(&list[i], i + 1);
    }
    total = n + extra;
    printf("\nMemory in use: %zu bytes for %d records\n",
           total * sizeof(Hazard), total);

    /* calloc: zero-initialised counters for severity 1-5 */
    count = (int *)calloc(6, sizeof(int));
    if (count == NULL) {
        printf("Memory allocation failed.\n");
        free(list);
        return 1;
    }
    for (i = 0; i < total; i++)
        count[list[i].severity]++;
    printf("\n--- Hazards by Severity ---\n");
    for (i = 1; i <= 5; i++)
        printf("Severity %d : %d\n", i, count[i]);

    /* Text file: formatted write (fprintf) and read (fscanf) */
    fp = fopen("hazards.txt", "w");
    if (fp == NULL) {
        printf("Cannot create hazards.txt\n");
        return 1;
    }
    for (i = 0; i < total; i++)
        fprintf(fp, "%d|%s|%s|%d\n", list[i].id, list[i].type,
                list[i].road, list[i].severity);
    fclose(fp);

    fp = fopen("hazards.txt", "r");
    printf("\n--- Records read from hazards.txt ---\n");
    while (fscanf(fp, "%d|%19[^|]|%29[^|]|%d", &one.id, one.type,
                  one.road, &one.severity) == 4)
        printf("%-3d %-14s %-12s %d\n", one.id, one.type, one.road, one.severity);
    textSize = fileSize(fp);
    fclose(fp);

    /* Binary file: fwrite / fread with file positioning */
    fp = fopen("hazards.dat", "wb");
    if (fp == NULL) {
        printf("Cannot create hazards.dat\n");
        return 1;
    }
    fwrite(list, sizeof(Hazard), total, fp);
    fclose(fp);

    fp = fopen("hazards.dat", "rb");
    sprintf(prompt, "\nEnter record number to read directly from binary file (1-%d): ", total);
    k = readInt(prompt, 1, total);

    fseek(fp, (long)(k - 1) * (long)sizeof(Hazard), SEEK_SET);
    printf("File position after fseek : %ld\n", ftell(fp));
    fread(&one, sizeof(Hazard), 1, fp);
    printf("Record %d : %s, %s, severity %d\n", one.id, one.type, one.road, one.severity);
    rewind(fp);
    printf("File position after rewind: %ld\n", ftell(fp));
    binSize = fileSize(fp);
    fclose(fp);

    printf("\n--- Text vs Binary File ---\n");
    printf("hazards.txt : %ld bytes (readable)\n", textSize);
    printf("hazards.dat : %ld bytes (%d records x %zu bytes)\n",
           binSize, total, sizeof(Hazard));

    /* free: release dynamically allocated memory */
    free(list);
    free(count);
    list = NULL;
    count = NULL;
    printf("\nMemory released.\n");
    return 0;
}
