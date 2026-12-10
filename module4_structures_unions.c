/*
 * Smart Traffic Pothole & Hazard Tracker
 * Module 4: Structures, Unions and User-Defined Data Types
 */
#include <stdio.h>

#define N 3

/* Enumerations (user-defined constant sets) */
typedef enum { POTHOLE = 1, WATERLOGGING, BROKEN_SIGNAL, ACCIDENT } HazardType;
typedef enum { PENDING, IN_PROGRESS, FIXED } Status;

/* Structure for date (used as a nested structure) */
typedef struct {
    int day, month, year;
} Date;

/* Union: one memory block shared by hazard-specific details */
typedef union {
    float depthCm;       /* pothole / waterlogging */
    int   vehicles;      /* accident */
    char  faultCode[10]; /* broken signal */
} Detail;

/* Same members as a structure, used only to compare memory size */
typedef struct {
    float depthCm;
    int   vehicles;
    char  faultCode[10];
} DetailStruct;

/* Main structure with a nested structure (Date) and a union (Detail) */
typedef struct {
    int        id;
    HazardType type;
    char       road[30];
    int        severity;
    Date       reported;
    Status     status;
    Detail     extra;
} Hazard;

const char *typeName[]   = {"", "Pothole", "Waterlogging", "Broken Signal", "Accident"};
const char *statusName[] = {"Pending", "In Progress", "Fixed"};

int main(void)
{
    Hazard list[N];
    int i, t, best = 0;
    char detailText[30];

    printf("=== Module 4: Structures, Unions and Typedef ===\n\n");

    for (i = 0; i < N; i++) {
        printf("--- Hazard %d ---\n", i + 1);
        list[i].id = i + 1;

        do {
            printf("Type (1=Pothole 2=Waterlogging 3=Broken Signal 4=Accident): ");
            scanf("%d", &t);
            if (t < 1 || t > 4)
                printf("Invalid type!\n");
        } while (t < 1 || t > 4);
        list[i].type = (HazardType)t;

        printf("Road name (no spaces): ");
        scanf("%29s", list[i].road);

        do {
            printf("Severity (1-5): ");
            scanf("%d", &list[i].severity);
            if (list[i].severity < 1 || list[i].severity > 5)
                printf("Invalid severity!\n");
        } while (list[i].severity < 1 || list[i].severity > 5);

        printf("Date reported (dd mm yyyy): ");
        scanf("%d %d %d", &list[i].reported.day,
              &list[i].reported.month, &list[i].reported.year);

        switch (list[i].type) {
            case POTHOLE:
            case WATERLOGGING:
                printf("Depth in cm: ");
                scanf("%f", &list[i].extra.depthCm);
                break;
            case BROKEN_SIGNAL:
                printf("Fault code: ");
                scanf("%9s", list[i].extra.faultCode);
                break;
            case ACCIDENT:
                printf("Vehicles involved: ");
                scanf("%d", &list[i].extra.vehicles);
                break;
        }
        list[i].status = PENDING;
        printf("\n");
    }

    /* Find highest-severity hazard and update its status */
    for (i = 1; i < N; i++)
        if (list[i].severity > list[best].severity)
            best = i;
    list[best].status = IN_PROGRESS;
    printf("Hazard ID %d has the highest severity and is now %s.\n\n",
           list[best].id, statusName[list[best].status]);

    printf("%-3s %-14s %-12s %-4s %-11s %-12s %s\n",
           "ID", "Type", "Road", "Sev", "Date", "Status", "Detail");
    for (i = 0; i < N; i++) {
        switch (list[i].type) {
            case POTHOLE:
            case WATERLOGGING:
                snprintf(detailText, sizeof detailText, "Depth %.1f cm", list[i].extra.depthCm);
                break;
            case BROKEN_SIGNAL:
                snprintf(detailText, sizeof detailText, "Fault %s", list[i].extra.faultCode);
                break;
            default:
                snprintf(detailText, sizeof detailText, "Vehicles %d", list[i].extra.vehicles);
        }
        printf("%-3d %-14s %-12s %-4d %02d/%02d/%04d  %-12s %s\n",
               list[i].id, typeName[list[i].type], list[i].road, list[i].severity,
               list[i].reported.day, list[i].reported.month, list[i].reported.year,
               statusName[list[i].status], detailText);
    }

    printf("\n--- Structure vs Union (memory) ---\n");
    printf("Size of structure DetailStruct : %zu bytes\n", sizeof(DetailStruct));
    printf("Size of union Detail           : %zu bytes\n", sizeof(Detail));
    printf("Size of structure Hazard       : %zu bytes\n", sizeof(Hazard));

    return 0;
}
