// 0-1 Knapsack (C)
#include <stdio.h>

int max(int a, int b)
{
    return (a > b) ? a : b;
}

int knapSack(int W, int wt[], int val[], int n)
{
    int dp[n + 1][W + 1];
    for (int i = 0; i <= n; i++)
    {
        for (int w = 0; w <= W; w++)
        {
            if (i == 0 || w == 0)
                dp[i][w] = 0;
            else if (wt[i - 1] <= w)
                dp[i][w] = max(val[i - 1] + dp[i - 1][w - wt[i - 1]], dp[i - 1][w]);
            else
                dp[i][w] = dp[i - 1][w];
        }
    }
    return dp[n][W];
}

int main()
{
    int val[] = {60, 100, 120};
    int wt[] = {10, 20, 30};
    int W = 50;

    printf("Max value: %d\n", knapSack(W, wt, val, 3));
    return 0;
}
Algorithm:
1. Input: arrays wt[], val[] of n items and knapsack capacity W.
2. Create table dp[n+1][W+1]; set dp[0][w] = 0 and dp[i][0] = 0 (base case).
3. For i = 1 to n and for w = 1 to W (item i is wt[i-1], val[i-1]):
4. If wt[i-1] > w (too heavy): dp[i][w] = dp[i-1][w] (skip).
5. Else: dp[i][w] = max( val[i-1] + dp[i-1][w-wt[i-1]] (take), dp[i-1][w] (skip) ).
6. Answer (maximum value) = dp[n][W].
