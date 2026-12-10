/*
 * Smart Traffic Pothole & Hazard Tracker  (C Programming - PBL)
 * Combined project program: Modules 1 to 5
 *
 *  Module 1 : variables, constants, data types, input/output, algorithm
 *  Module 2 : operators, if-else, loops, arrays, matrix, strings
 *  Module 3 : functions, call by value/reference, recursion, scope,
 *             storage classes (static, extern, register), pointers
 *  Module 4 : structure, nested structure, array of structures, union,
 *             enum, typedef
 *  Module 5 : malloc, calloc, realloc, free, text and binary files,
 *             fseek / ftell / rewind
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define DATA_FILE  "hazards.dat"
#define TEXT_FILE  "hazards.txt"
#define START_SIZE 4
#define ZONES      3
#define TYPES      4

/* ---------- Module 4: user-defined data types ---------- */
typedef enum { POTHOLE = 1, WATERLOGGING, BROKEN_SIGNAL, ACCIDENT } HazardType;
typedef enum { PENDING, IN_PROGRESS, FIXED } Status;

typedef struct {
    int day, month, year;
} Date;

typedef union {
    float depthCm;       /* pothole / waterlogging */
    int   vehicles;      /* accident */
    char  faultCode[10]; /* broken signal */
} Detail;

typedef struct {         /* same members as Detail, for size comparison */
    float depthCm;
    int   vehicles;
    char  faultCode[10];
} DetailStruct;

typedef struct {
    int        id;
    HazardType type;
    char       road[30];
    int        zone;
    int        severity;
    Date       reported;     /* nested structure */
    Status     status;
    Detail     extra;        /* union */
} Hazard;

/* ---------- Module 3: global variable and constant tables ---------- */
float baseCost = 1000.0f;
const char *typeName[]   = {"", "Pothole", "Waterlogging", "Broken Signal", "Accident"};
const char *statusName[] = {"Pending", "In Progress", "Fixed"};

/* ---------- Input helpers (Modules 1 and 2) ---------- */
void readLine(const char *prompt, char *buf, int size)
{
    int c;
    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) {
        printf("\nInput ended. Exiting.\n");
        exit(1);
    }
    if (strchr(buf, '\n') == NULL) {
        while ((c = getchar()) != '\n' && c != EOF)
            ;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

/* Reads a non-empty text field into dest (spaces allowed).
 * '|' is replaced with '-' because it separates fields in the text file. */
void readText(const char *prompt, char *dest, int size)
{
    char line[100], *p;
    int i;
    do {
        readLine(prompt, line, sizeof line);
        p = line;
        while (*p == ' ')
            p++;
        if (*p == '\0')
            printf("  Field cannot be empty!\n");
    } while (*p == '\0');
    strncpy(dest, p, size - 1);
    dest[size - 1] = '\0';
    for (i = 0; dest[i] != '\0'; i++)
        if (dest[i] == '|')
            dest[i] = '-';
}

/* Reads an integer between min and max; repeats until the input is valid. */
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

/* Reads a decimal number between min and max; repeats until valid. */
float readFloat(const char *prompt, float min, float max)
{
    char line[50], *end;
    float v;
    for (;;) {
        readLine(prompt, line, sizeof line);
        v = strtof(line, &end);
        if (end != line && *end == '\0' && v >= min && v <= max)
            return v;
        printf("  Invalid! Enter a number from %.0f to %.0f.\n", min, max);
    }
}

/* Reads a date as dd mm yyyy and stores it in the nested Date structure. */
void readDate(Date *d)
{
    char line[50];
    int day, month, year;
    for (;;) {
        readLine("Date reported (dd mm yyyy): ", line, sizeof line);
        if (sscanf(line, "%d %d %d", &day, &month, &year) == 3 &&
            day >= 1 && day <= 31 && month >= 1 && month <= 12 &&
            year >= 2000 && year <= 2100) {
            d->day = day;
            d->month = month;
            d->year = year;
            return;
        }
        printf("  Invalid date! Use dd mm yyyy, for example 12 10 2026.\n");
    }
}

/* ---------- Module 3: user-defined functions ---------- */
int validateSeverity(int s)
{
    return (s >= 1 && s <= 5);
}

/* Returns the priority label (Low, Medium or High) for a severity level. */
const char *getPriority(int s)
{
    if (s <= 2)
        return "Low";
    else if (s == 3)
        return "Medium";
    return "High";
}

/* Counts hazards added in this run; the static variable keeps its value. */
int logAdd(void)                 /* static: keeps its value between calls */
{
    static int added = 0;
    return ++added;
}

/* Estimated repair cost = global baseCost x severity. */
float repairCost(int s)          /* extern: uses the global baseCost */
{
    extern float baseCost;
    return baseCost * s;
}

/* Call by value: the function changes only its own copy of s. */
int escalateByValue(int s)       /* call by value: works on a copy */
{
    s = s + 1;
    if (s > 5)
        s = 5;
    return s;
}

/* Call by reference: the pointer lets the function change the original. */
void escalateByRef(int *s)       /* call by reference: changes the original */
{
    if (*s < 5)
        (*s)++;
}

/* Finds the lowest and highest severity by walking a pointer over the array. */
void findMinMax(const Hazard *h, int n, int *min, int *max)
{
    const Hazard *p;
    *min = *max = h->severity;
    for (p = h; p < h + n; p++) {
        if (p->severity < *min) *min = p->severity;
        if (p->severity > *max) *max = p->severity;
    }
}

/* Recursive total of severity values: first item + total of the rest. */
int sumSeverity(const Hazard *h, int n)     /* recursion */
{
    if (n == 0)
        return 0;
    return h->severity + sumSeverity(h + 1, n - 1);
}

/* Counts hazards with severity 4 or 5 using pointer arithmetic. */
int countHigh(const Hazard *h, int n)
{
    register int i;
    int c = 0;
    for (i = 0; i < n; i++)
        if ((h + i)->severity >= 4)
            c++;
    return c;
}

/* Returns a pointer to the hazard with the given ID, or NULL if not found. */
Hazard *findById(Hazard *list, int count, int id)
{
    int i;
    for (i = 0; i < count; i++)
        if (list[i].id == id)
            return &list[i];
    return NULL;
}

/* ---------- Display helpers ---------- */
void detailText(const Hazard *h, char *buf, size_t n)
{
    switch (h->type) {
        case POTHOLE:
        case WATERLOGGING:
            snprintf(buf, n, "Depth %.1f cm", h->extra.depthCm);
            break;
        case BROKEN_SIGNAL:
            snprintf(buf, n, "Fault %s", h->extra.faultCode);
            break;
        default:
            snprintf(buf, n, "Vehicles %d", h->extra.vehicles);
    }
}

/* Prints the column headings of the hazard table. */
void printHeader(void)
{
    printf("%-3s %-14s %-14s %-4s %-4s %-12s %-12s %s\n",
           "ID", "Type", "Road", "Zone", "Sev", "Date", "Status", "Detail");
}

/* Prints one hazard as a table row. */
void printRow(const Hazard *h)
{
    char d[30];
    detailText(h, d, sizeof d);
    printf("%-3d %-14s %-14s %-4d %-4d %02d/%02d/%04d   %-12s %s\n",
           h->id, typeName[h->type], h->road, h->zone, h->severity,
           h->reported.day, h->reported.month, h->reported.year,
           statusName[h->status], d);
}

/* Copies src to dst in lower case (used for case-insensitive search). */
void toLowerCopy(const char *src, char *dst, size_t n)
{
    size_t i;
    for (i = 0; i + 1 < n && src[i] != '\0'; i++)
        dst[i] = (char)tolower((unsigned char)src[i]);
    dst[i] = '\0';
}

/* ---------- Module 5: dynamic memory ---------- */
int ensureCapacity(Hazard **list, int count, int *capacity)
{
    Hazard *bigger;
    if (count < *capacity)
        return 1;
    bigger = (Hazard *)realloc(*list, (size_t)(*capacity) * 2 * sizeof(Hazard));
    if (bigger == NULL) {
        printf("Not enough memory to store more hazards.\n");
        return 0;
    }
    *list = bigger;
    *capacity *= 2;
    printf("(memory grown: space for %d hazards)\n", *capacity);
    return 1;
}

/* ---------- Menu actions ---------- */
void addHazard(Hazard **list, int *count, int *capacity)
{
    Hazard *h;
    int i, maxId = 0;

    if (!ensureCapacity(list, *count, capacity))
        return;
    for (i = 0; i < *count; i++)
        if ((*list)[i].id > maxId)
            maxId = (*list)[i].id;

    h = &(*list)[*count];
    memset(h, 0, sizeof(Hazard));
    h->id = maxId + 1;
    h->type = (HazardType)readInt(
        "Type (1=Pothole 2=Waterlogging 3=Broken Signal 4=Accident): ", 1, 4);
    readText("Road: ", h->road, sizeof h->road);
    h->zone = readInt("Zone (1-3): ", 1, ZONES);
    h->severity = readInt("Severity (1-5): ", 1, 5);
    readDate(&h->reported);

    switch (h->type) {
        case POTHOLE:
        case WATERLOGGING:
            h->extra.depthCm = readFloat("Depth in cm: ", 0, 500);
            break;
        case BROKEN_SIGNAL:
            readText("Fault code: ", h->extra.faultCode, sizeof h->extra.faultCode);
            break;
        case ACCIDENT:
            h->extra.vehicles = readInt("Vehicles involved: ", 1, 50);
            break;
    }
    h->status = PENDING;
    (*count)++;
    printf("Hazard %d added (report no. %d in this session).\n", h->id, logAdd());
}

/* Displays all hazards in a table. */
void viewAll(const Hazard *list, int count)
{
    int i;
    if (count == 0) {
        printf("No hazards recorded yet.\n");
        return;
    }
    printHeader();
    for (i = 0; i < count; i++)
        printRow(&list[i]);
}

/* Shows totals, average, lowest/highest, priority counts and repair cost. */
void summary(const Hazard *list, int count)
{
    int *counts, i, total, min, max;
    float avg, cost = 0.0f;

    if (count == 0) {
        printf("No hazards recorded yet.\n");
        return;
    }
    counts = (int *)calloc(6, sizeof(int));          /* calloc: zero-filled */
    if (counts == NULL) {
        printf("Not enough memory.\n");
        return;
    }
    for (i = 0; i < count; i++) {
        counts[list[i].severity]++;
        cost += repairCost(list[i].severity);
    }
    total = sumSeverity(list, count);
    avg = (float)total / count;
    findMinMax(list, count, &min, &max);

    printf("\n--- Severity Summary ---\n");
    printf("Total hazards    : %d\n", count);
    printf("Total severity   : %d\n", total);
    printf("Average severity : %.2f\n", avg);
    printf("Lowest / Highest : %d / %d\n", min, max);
    printf("Low/Medium/High  : %d/%d/%d\n",
           counts[1] + counts[2], counts[3], counts[4] + counts[5]);
    printf("High priority    : %d\n", countHigh(list, count));
    printf("Estimated repair cost: Rs. %.2f\n", cost);
    free(counts);
}

/* Counts hazards by zone and type in a 2D array and prints row/column totals. */
void zoneMatrix(const Hazard *list, int count)
{
    int m[ZONES][TYPES] = {{0}}, colTotal[TYPES] = {0, 0, 0, 0};
    int i, j, rowTotal;

    for (i = 0; i < count; i++)
        m[list[i].zone - 1][list[i].type - 1]++;

    printf("\n--- Zone-wise Hazard Matrix ---\n");
    printf("Zone  Pothole  Waterlog  Signal  Accident  Total\n");
    for (i = 0; i < ZONES; i++) {
        rowTotal = 0;
        for (j = 0; j < TYPES; j++) {
            rowTotal += m[i][j];
            colTotal[j] += m[i][j];
        }
        printf("  %d   %6d  %8d  %6d  %8d  %5d\n",
               i + 1, m[i][0], m[i][1], m[i][2], m[i][3], rowTotal);
    }
    printf("Total %6d  %8d  %6d  %8d\n", colTotal[0], colTotal[1], colTotal[2], colTotal[3]);
}

/* Lists hazards whose road name contains the search text (ignores case). */
void searchRoad(const Hazard *list, int count)
{
    char key[30], a[30], b[30];
    int i, found = 0;

    readText("Search road name: ", key, sizeof key);
    toLowerCopy(key, a, sizeof a);
    for (i = 0; i < count; i++) {
        toLowerCopy(list[i].road, b, sizeof b);
        if (strstr(b, a) != NULL) {
            if (found == 0)
                printHeader();
            printRow(&list[i]);
            found++;
        }
    }
    if (found == 0)
        printf("No hazard found on \"%s\".\n", key);
}

/* Raises the severity of one hazard; shows call by value, then call by reference. */
void escalate(Hazard *list, int count)
{
    Hazard *h;
    int preview;

    if (count == 0) {
        printf("No hazards recorded yet.\n");
        return;
    }
    h = findById(list, count, readInt("Hazard ID to escalate: ", 1, 100000));
    if (h == NULL) {
        printf("No hazard with that ID.\n");
        return;
    }
    preview = escalateByValue(h->severity);
    printf("Call by value   : copy becomes %d, original is still %d\n", preview, h->severity);
    escalateByRef(&h->severity);
    printf("Call by reference: severity is now %d (%s priority)\n",
           h->severity, getPriority(h->severity));
}

/* Changes the status (enum) of one hazard. */
void updateStatus(Hazard *list, int count)
{
    Hazard *h;

    if (count == 0) {
        printf("No hazards recorded yet.\n");
        return;
    }
    h = findById(list, count, readInt("Hazard ID: ", 1, 100000));
    if (h == NULL) {
        printf("No hazard with that ID.\n");
        return;
    }
    h->status = (Status)(readInt("New status (1=Pending 2=In Progress 3=Fixed): ", 1, 3) - 1);
    printf("Hazard %d is now %s.\n", h->id, statusName[h->status]);
}

/* ---------- Module 5: file handling ---------- */
long sizeByName(const char *name)
{
    FILE *fp = fopen(name, "rb");
    long size;
    if (fp == NULL)
        return -1;
    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    fclose(fp);
    return size;
}

/* Saves all hazards to a readable text file and to a binary file. */
void saveFiles(const Hazard *list, int count)
{
    FILE *fp;
    int i;
    char d[30];

    fp = fopen(TEXT_FILE, "w");                       /* text file */
    if (fp == NULL) {
        printf("Cannot create %s\n", TEXT_FILE);
        return;
    }
    for (i = 0; i < count; i++) {
        detailText(&list[i], d, sizeof d);
        fprintf(fp, "%d|%s|%s|%d|%d|%02d/%02d/%04d|%s|%s\n", list[i].id,
                typeName[list[i].type], list[i].road, list[i].zone, list[i].severity,
                list[i].reported.day, list[i].reported.month, list[i].reported.year,
                statusName[list[i].status], d);
    }
    fclose(fp);

    fp = fopen(DATA_FILE, "wb");                      /* binary file */
    if (fp == NULL) {
        printf("Cannot create %s\n", DATA_FILE);
        return;
    }
    fwrite(list, sizeof(Hazard), count, fp);
    fclose(fp);
    printf("Saved %d hazard(s) to %s and %s.\n", count, TEXT_FILE, DATA_FILE);
}

/* Loads saved hazards from the binary file at start-up and skips invalid records. */
int loadFile(Hazard **list, int *capacity)
{
    FILE *fp = fopen(DATA_FILE, "rb");
    Hazard *tmp;
    long size;
    int n, i, kept = 0;

    if (fp == NULL)
        return 0;
    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    rewind(fp);
    n = (int)(size / (long)sizeof(Hazard));
    if (n > *capacity) {
        tmp = (Hazard *)realloc(*list, (size_t)n * sizeof(Hazard));
        if (tmp == NULL) {
            fclose(fp);
            return 0;
        }
        *list = tmp;
        *capacity = n;
    }
    n = (int)fread(*list, sizeof(Hazard), n, fp);
    fclose(fp);
    for (i = 0; i < n; i++)
        if (validateSeverity((*list)[i].severity) && (*list)[i].type >= 1 && (*list)[i].type <= 4 &&
            (*list)[i].zone >= 1 && (*list)[i].zone <= ZONES)
            (*list)[kept++] = (*list)[i];
    printf("Loaded %d hazard(s) from %s (%ld bytes).\n", kept, DATA_FILE, size);
    return kept;
}

/* Jumps straight to one record in the binary file using fseek. */
void readRecordFromFile(void)
{
    FILE *fp = fopen(DATA_FILE, "rb");
    Hazard h;
    char prompt[80];
    long size;
    int total, k;

    if (fp == NULL) {
        printf("No saved file found. Save the data first.\n");
        return;
    }
    fseek(fp, 0, SEEK_END);
    size = ftell(fp);
    total = (int)(size / (long)sizeof(Hazard));
    if (total == 0) {
        printf("The file has no records.\n");
        fclose(fp);
        return;
    }
    sprintf(prompt, "Record number to read directly from file (1-%d): ", total);
    k = readInt(prompt, 1, total);
    fseek(fp, (long)(k - 1) * (long)sizeof(Hazard), SEEK_SET);
    printf("File position after fseek : %ld\n", ftell(fp));
    if (fread(&h, sizeof(Hazard), 1, fp) == 1) {
        printHeader();
        printRow(&h);
    }
    rewind(fp);
    printf("File position after rewind: %ld\n", ftell(fp));
    fclose(fp);
}

/* Shows memory in use, file sizes and the union vs structure size. */
void showInfo(int count, int capacity)
{
    long t = sizeByName(TEXT_FILE), b = sizeByName(DATA_FILE);

    printf("\n--- Memory and File Information ---\n");
    printf("Records in memory : %d of %d (%zu bytes allocated)\n",
           count, capacity, (size_t)capacity * sizeof(Hazard));
    printf("Size of Hazard    : %zu bytes\n", sizeof(Hazard));
    printf("Union Detail      : %zu bytes\n", sizeof(Detail));
    printf("Same as structure : %zu bytes\n", sizeof(DetailStruct));
    if (t >= 0)
        printf("%s : %ld bytes (text, readable)\n", TEXT_FILE, t);
    else
        printf("%s : not created yet\n", TEXT_FILE);
    if (b >= 0)
        printf("%s : %ld bytes (binary)\n", DATA_FILE, b);
    else
        printf("%s : not created yet\n", DATA_FILE);
}

/* Prints the main menu. */
void printMenu(void)
{
    printf("\n==== SMART TRAFFIC HAZARD TRACKER ====\n");
    printf(" 1. Add hazard\n");
    printf(" 2. View all hazards\n");
    printf(" 3. Severity summary\n");
    printf(" 4. Zone-wise hazard matrix\n");
    printf(" 5. Search by road\n");
    printf(" 6. Escalate severity\n");
    printf(" 7. Update status\n");
    printf(" 8. Save to files\n");
    printf(" 9. Read one record from file\n");
    printf("10. Memory and file information\n");
    printf(" 0. Exit\n");
}

/* Program starts here: allocate memory, load saved data, run the menu loop,
 * then save, free the memory and exit. */
int main(void)
{
    Hazard *list;
    int count, capacity = START_SIZE, choice;

    list = (Hazard *)malloc((size_t)capacity * sizeof(Hazard));     /* malloc */
    if (list == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }
    printf("=== Smart Traffic Pothole & Hazard Tracker ===\n");
    count = loadFile(&list, &capacity);
    if (sizeByName(DATA_FILE) < 0)
        printf("No saved data found, starting fresh.\n");

    do {
        printMenu();
        choice = readInt("Choice: ", 0, 10);
        switch (choice) {
            case 1:  addHazard(&list, &count, &capacity); break;
            case 2:  viewAll(list, count);                break;
            case 3:  summary(list, count);                break;
            case 4:  zoneMatrix(list, count);             break;
            case 5:  searchRoad(list, count);             break;
            case 6:  escalate(list, count);               break;
            case 7:  updateStatus(list, count);           break;
            case 8:  saveFiles(list, count);              break;
            case 9:  readRecordFromFile();                break;
            case 10: showInfo(count, capacity);           break;
            default: break;
        }
    } while (choice != 0);

    saveFiles(list, count);
    free(list);                                                      /* free */
    list = NULL;
    printf("Memory released. Goodbye!\n");
    return 0;
}
