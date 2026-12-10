/*
 * Smart Traffic Pothole & Hazard Tracker
 * Module 1: Programming Fundamentals and Algorithm Design
 */
#include <stdio.h>

#define MAX_SEVERITY 5

int main(void)
{
    char type[20], location[30];
    int severity;

    printf("=== Smart Traffic Pothole & Hazard Tracker ===\n");

    printf("Enter hazard type (e.g. Pothole): ");
    scanf("%19s", type);

    printf("Enter location (no spaces): ");
    scanf("%29s", location);

    do {
        printf("Enter severity (1-%d): ", MAX_SEVERITY);
        scanf("%d", &severity);
        if (severity < 1 || severity > MAX_SEVERITY)
            printf("Invalid severity. Try again.\n");
    } while (severity < 1 || severity > MAX_SEVERITY);

    printf("\n--- Hazard Report ---\n");
    printf("Type     : %s\n", type);
    printf("Location : %s\n", location);
    printf("Severity : %d\n", severity);

    if (severity <= 2)
        printf("Priority : Low\n");
    else if (severity == 3)
        printf("Priority : Medium\n");
    else
        printf("Priority : High\n");

    return 0;
}
