#include <stdio.h>

int main()
{
    int n, i, j, temp;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    int at[n], bt[n], pr[n];
    int ct[n], tat[n], wt[n], rt[n], p[n];

    // Input
    for(i = 0; i < n; i++)
    {
        p[i] = i + 1;

        printf("\nEnter Arrival Time for P%d: ", p[i]);
        scanf("%d", &at[i]);

        printf("Enter Burst Time for P%d: ", p[i]);
        scanf("%d", &bt[i]);

        printf("Enter Priority for P%d: ", p[i]);
        scanf("%d", &pr[i]);
    }

    // Sorting according to Priority
    // Lower number = Higher priority
    for(i = 0; i < n - 1; i++)
    {
        for(j = i + 1; j < n; j++)
        {
            if(pr[i] > pr[j])
            {
                // Swap Priority
                temp = pr[i];
                pr[i] = pr[j];
                pr[j] = temp;

                // Swap AT
                temp = at[i];
                at[i] = at[j];
                at[j] = temp;

                // Swap BT
                temp = bt[i];
                bt[i] = bt[j];
                bt[j] = temp;

                // Swap Process Number
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    // Calculate CT
    for(i = 0; i < n; i++)
    {
        if(i == 0)
        {
            ct[i] = at[i] + bt[i];
        }
        else
        {
            if(ct[i - 1] < at[i])
            {
                ct[i] = at[i] + bt[i];
            }
            else
            {
                ct[i] = ct[i - 1] + bt[i];
            }
        }

        // Calculate TAT, WT, RT
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
        rt[i] = wt[i];
    }

    // Output
    printf("\nP\tAT\tBT\tPR\tCT\tTAT\tWT\tRT\n");

    for(i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i], at[i], bt[i], pr[i],
               ct[i], tat[i], wt[i], rt[i]);
    }

    return 0;
}

































/*
# Priority Scheduling — Short Explanation

## Theory

Priority Scheduling executes processes according to their **priority value**.

* Higher priority process executes first.
* In this code:

```text
Lower number = Higher priority
```

Example:

| Process | Priority |
| ------- | -------- |
| P1      | 3        |
| P2      | 1        |
| P3      | 2        |

Execution:

```text id="0iyk5l"
P2 → P3 → P1
```

---

# Important Terms

| Term | Meaning         |
| ---- | --------------- |
| AT   | Arrival Time    |
| BT   | Burst Time      |
| PR   | Priority        |
| CT   | Completion Time |
| TAT  | Turnaround Time |
| WT   | Waiting Time    |
| RT   | Response Time   |

---

# Formulas

## Turnaround Time

TAT = CT - AT

## Waiting Time

WT = TAT - BT

## Response Time

RT = WT

(For non-preemptive priority scheduling)

---

# Short Code Explanation

## 1. Input

User enters:

* Arrival Time
* Burst Time
* Priority

---

## 2. Sorting by Priority

```c id="4gv2hu"
if(pr[i] > pr[j])
```

Processes are sorted according to priority.

Smaller priority number executes first.

---

## 3. Swapping

The code swaps:

* Priority
* Arrival Time
* Burst Time
* Process number

So correct process data stays together.

---

## 4. Completion Time

```c id="bl6jn7"
ct[i] = ct[i - 1] + bt[i];
```

Current process starts after previous process finishes.

If CPU is idle:

```c id="5mgscn"
ct[i] = at[i] + bt[i];
```

---

## 5. TAT, WT, RT

```c id="8oh5pm"
tat[i] = ct[i] - at[i];
wt[i] = tat[i] - bt[i];
rt[i] = wt[i];
```

---

# Advantages

* Important processes execute first
* Better for real-time systems

---

# Disadvantages

* Low priority processes may starve
* Priority decision may be difficult

*/