#include <stdio.h>
#include <stdlib.h>

#define MAX_N 5005

static int h[MAX_N];

/*
 * Compute trapped rainwater in the hole-free segment [left..right]
 * using the standard two-pointer method in O(right - left + 1) time.
 * If remove_idx is within [left..right], treat h[remove_idx] as 0.
 */
static long long compute_segment_water(int left, int right, int remove_idx)
{
    int l = left;
    int r = right;
    int left_max = 0;
    int right_max = 0;
    long long water = 0;

    while (l <= r)
    {
        int hl = (l == remove_idx) ? 0 : h[l];
        int hr = (r == remove_idx) ? 0 : h[r];

        if (hl <= hr)
        {
            if (hl >= left_max)
            {
                left_max = hl;
            }
            else
            {
                water += left_max - hl;
            }
            l++;
        }
        else
        {
            if (hr >= right_max)
            {
                right_max = hr;
            }
            else
            {
                water += right_max - hr;
            }
            r--;
        }
    }
    return water;
}

int main(void)
{
    int T;
    if (scanf("%d", &T) != 1)
        return 0;

    for (int tc = 1; tc <= T; tc++)
    {
        int N;
        if (scanf("%d", &N) != 1)
            break;

        for (int i = 1; i <= N; i++)
        {
            scanf("%d", &h[i]);
        }

        /* First pass: identify hole-free segments and compute total baseline water */
        long long base_total = 0;
        int i = 1;
        while (i <= N)
        {
            if (h[i] == -1)
            {
                i++;
                continue;
            }
            int l = i;
            while (i <= N && h[i] != -1)
            {
                i++;
            }
            int r = i - 1;
            base_total += compute_segment_water(l, r, -1);
        }

        /* Second pass: try removing each dam with height > 0 inside its segment */
        long long best_water = -1;
        int best_pos = -1;

        i = 1;
        while (i <= N)
        {
            if (h[i] == -1)
            {
                i++;
                continue;
            }
            int l = i;
            while (i <= N && h[i] != -1)
            {
                i++;
            }
            int r = i - 1;

            long long seg_base = compute_segment_water(l, r, -1);

            for (int pos = l; pos <= r; pos++)
            {
                if (h[pos] <= 0)
                    continue; /* Can only remove dams with height > 0 */

                long long seg_new = compute_segment_water(l, r, pos);
                long long total = base_total - seg_base + seg_new;

                /* Strict '>' keeps the smallest index on ties */
                if (total > best_water)
                {
                    best_water = total;
                    best_pos = pos;
                }
            }
        }

        /* Output with one blank line between cases and no trailing newline at EOF */
        if (tc > 1)
        {
            printf("\n\n");
        }
        printf("Case %d:\nRemove: %d\nMaximum water: %lld", tc, best_pos, best_water);
    }

    return 0;
}