Name: Joel CC Ting

Class ID: 414410068

Brief description: 

  prob1.c : Problem 1. Alternating merge sort
  
    In this program, merge sort does not follow its normal way to arrange elements from small to large. 
  Instead, it alternates among each pass: in odd passes, keys are arranged according to ascending order;
  in even passes keys are arranged according to descending order.

    The code starts by creating an Sorting object containing two arrays. Those two arrays are
  alternatively used to save memory allocations and releases.

    The merge width iterating from 1, 2, 4, 8, ... indicates whether a pass is odd or even by checking
  the position where the nonzero bit shows up. If it's odd, function merge_ascending is called; if even,
  merge_descending is called. And then the unfinished array is reversely appended.

    After each pass, the pointers definied within the Sorting object swaps the pointers.

  prob2.c : Problem 2. Operating room scheduling

    In this program, dynamic programming, a problem-solving technique, is applied. Since the addition
  of importance can go beyond the upper bound of integers, the type is defined as long long in the object.

    First, the surgery scheduling is arranged based on the end time into an ascending order starting from 
  index 1 (1-based). 
  
    Array dp[i] represents the previous i surgeries and keeps the accumulated importance of surgeries 
  i = 0, 1, ..., i-1. For each surgery in the sorted array, find proper previous end time, and determine 
  dp[i] = max{dp[i - 1], dp[prev] + importance_i}. If the schedule contains n items, dp[n] will contain
  the sum of importance.

Other issues: None

