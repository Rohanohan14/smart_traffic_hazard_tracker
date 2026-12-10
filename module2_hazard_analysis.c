/*
 * Smart Traffic Pothole & Hazard Tracker
 * Module 2: Expressions, Control Statements, Arrays and Strings
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define N 5
#define ZONES 3
#define TYPES 3

int main(void)
{
    int sev[N], i, j;
    int low = 0, medium = 0, high = 0, total = 0, max;
    float avg;
    char type[20];

    int week1[ZONES][TYPES] = {{3, 2, 1}, {4, 0, 2}, {1, 5, 3}};
    int week2[ZONES][TYPES] = {{2, 1, 0}, {3, 2, 1}, {0, 2, 4}};
    int sum[ZONES][TYPES], colTotal[TYPES] = {0, 0, 0}, rowTotal;

    printf("=== Module 2: Hazard Analysis ===\n\n");

    /* Part A: control logic and 1D array */
    printf("Enter severity (1-5) of %d hazards:\n", N);
    for (i = 0; i < N; i++) {
        do {
            printf("Hazard %d: ", i + 1);
            scanf("%d", &sev[i]);
            if (sev[i] < 1 || sev[i] > 5)
                printf("Invalid! Enter a value from 1 to 5.\n");
        } while (sev[i] < 1 || sev[i] > 5);
    }

    max = sev[0];
    for (i = 0; i < N; i++) {
        total += sev[i];
        if (sev[i] > max)
            max = sev[i];
        if (sev[i] <= 2)
            low++;
        else if (sev[i] == 3)
            medium++;
        else
            high++;
    }
    avg = (float)total / N;

    printf("\n--- Severity Summary ---\n");
    printf("Total severity   : %d\n", total);
    printf("Average severity : %.2f\n", avg);
    printf("Highest severity : %d\n", max);
    printf("Low/Medium/High  : %d/%d/%d\n", low, medium, high);

    /* Part B: matrix operations (zones x hazard types) */
    printf("\n--- Combined Weekly Hazard Matrix ---\n");
    printf("Zone  Pothole  Waterlog  Signal  Total\n");
    for (i = 0; i < ZONES; i++) {
        rowTotal = 0;
        for (j = 0; j < TYPES; j++) {
            sum[i][j] = week1[i][j] + week2[i][j];
            rowTotal += sum[i][j];
            colTotal[j] += sum[i][j];
        }
        printf("  %c   %6d  %8d  %6d  %5d\n", 'A' + i,
               sum[i][0], sum[i][1], sum[i][2], rowTotal);
    }
    printf("Total %6d  %8d  %6d\n", colTotal[0], colTotal[1], colTotal[2]);

    /* Part C: string handling */
    printf("\nEnter hazard type: ");
    scanf("%19s", type);
    printf("Length    : %d\n", (int)strlen(type));
    for (i = 0; type[i] != '\0'; i++)
        type[i] = toupper((unsigned char)type[i]);
    printf("Uppercase : %s\n", type);
    if (strcmp(type, "POTHOLE") == 0)
        printf("Action    : Road repair team alerted\n");
    else
        printf("Action    : Hazard logged for review\n");

    return 0;
}
