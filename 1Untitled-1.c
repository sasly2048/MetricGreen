// Activity Selection (C)
#include <stdio.h>

void activitySelection(int start[], int finish[], int n)
{
    int i = 0;

    printf("Selected: %d ", i);

    for (int j = 1; j < n; j++) {
        if (start[j] >= finish[i]) {
            printf("%d ", j);
            i = j;
        }
    }
}

int main()
{
    int s[] = {1, 3, 0, 5, 8, 5};
    int f[] = {2, 4, 6, 7, 9, 9};

    activitySelection(s, f, 6);
    return 0;
}
Algorithm:
1. Input: arrays start[] and finish[] of n activities.
2. Sort the activities in increasing order of finish time.
3. Select the first activity; set i = 0 (last selected).
4. Repeat for j = 1 to n-1:
5. If start[j] ≥ finish[i] (no overlap), select activity j and set i = j.
6. Otherwise skip activity j.
7. Print all selected activities.
