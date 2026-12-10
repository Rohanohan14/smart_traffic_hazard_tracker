/*
 * Smart Traffic Pothole & Hazard Tracker
 * Module 3: Functions and Pointers
 */
#include <stdio.h>

#define N 5

float baseCost = 1000.0f;                 /* global variable (file scope) */

/* ---------- Function prototypes ---------- */
int         validateSeverity(int s);
const char *getPriority(int s);
int         nextReportId(void);
float       repairCost(int s);
int         escalateByValue(int s);
void        escalateByRef(int *s);
void        findMinMax(const int *arr, int n, int *min, int *max);
int         sumRecursive(const int *arr, int n);
int         countHigh(const int *arr, int n);

/* Returns 1 if severity is within 1-5, else 0. */
int validateSeverity(int s)
{
    return (s >= 1 && s <= 5);
}

/* Returns the priority label for a severity level. */
const char *getPriority(int s)
{
    if (s <= 2)
        return "Low";
    else if (s == 3)
        return "Medium";
    return "High";
}

/* Storage class demo: static counter keeps its value between calls. */
int nextReportId(void)
{
    static int id = 100;
    return ++id;
}

/* Storage class demo: extern refers to the global baseCost. */
float repairCost(int s)
{
    extern float baseCost;
    return baseCost * s;
}

/* Call by value: works on a copy, caller's variable is unchanged. */
int escalateByValue(int s)
{
    s = s + 1;
    if (s > 5)
        s = 5;
    return s;
}

/* Call by reference: modifies the caller's variable through a pointer. */
void escalateByRef(int *s)
{
    if (*s < 5)
        (*s)++;
}

/* Finds minimum and maximum using pointer traversal. */
void findMinMax(const int *arr, int n, int *min, int *max)
{
    const int *p;
    *min = *max = *arr;
    for (p = arr; p < arr + n; p++) {
        if (*p < *min) *min = *p;
        if (*p > *max) *max = *p;
    }
}

/* Recursive function: sum of n severity values. */
int sumRecursive(const int *arr, int n)
{
    if (n == 0)
        return 0;
    return *arr + sumRecursive(arr + 1, n - 1);
}

/* Counts high-priority hazards (severity >= 4) using pointer arithmetic. */
int countHigh(const int *arr, int n)
{
    register int i;
    int count = 0;
    for (i = 0; i < n; i++)
        if (*(arr + i) >= 4)
            count++;
    return count;
}

int main(void)
{
    int sev[N], i, byVal, returned, byRef, min, max;
    float cost = 0.0f;

    printf("=== Module 3: Functions and Pointers ===\n\n");
    printf("Enter severity (1-5) of %d hazards:\n", N);
    for (i = 0; i < N; i++) {
        do {
            printf("Hazard %d: ", i + 1);
            scanf("%d", &sev[i]);
            if (!validateSeverity(sev[i]))
                printf("Invalid! Enter a value from 1 to 5.\n");
        } while (!validateSeverity(sev[i]));
    }

    printf("\n--- Report IDs and Priority ---\n");
    for (i = 0; i < N; i++) {
        printf("Hazard %d: ID %d, Severity %d, Priority %s\n",
               i + 1, nextReportId(), sev[i], getPriority(sev[i]));
        cost += repairCost(sev[i]);
    }

    byVal = sev[0];
    returned = escalateByValue(byVal);
    printf("\n--- Call by Value ---\n");
    printf("Original: %d | Returned: %d | Original after call: %d\n",
           sev[0], returned, byVal);

    byRef = sev[0];
    escalateByRef(&byRef);
    printf("\n--- Call by Reference ---\n");
    printf("Original: %d | After call: %d\n", sev[0], byRef);

    printf("\n--- Recursion ---\n");
    printf("Total severity (recursive): %d\n", sumRecursive(sev, N));

    findMinMax(sev, N, &min, &max);
    printf("\n--- Pointers ---\n");
    printf("Minimum severity : %d\n", min);
    printf("Maximum severity : %d\n", max);
    printf("High priority    : %d\n", countHigh(sev, N));

    printf("\nEstimated repair cost: Rs. %.2f\n", cost);
    return 0;
}
