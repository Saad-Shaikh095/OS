#include <stdio.h>

int main()
{
    int n, i, tq, time = 0, remain, flag = 0;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    int at[n], bt[n], rt_bt[n];
    int ct[n], tat[n], wt[n], rt[n], p[n];

    // Input
    for(i = 0; i < n; i++)
    {
        p[i] = i + 1;

        printf("\nEnter Arrival Time for P%d: ", p[i]);
        scanf("%d", &at[i]);

        printf("Enter Burst Time for P%d: ", p[i]);
        scanf("%d", &bt[i]);

        rt_bt[i] = bt[i];
        rt[i] = -1;
    }

    printf("\nEnter Time Quantum: ");
    scanf("%d", &tq);

    remain = n;

    // Round Robin Logic
    while(remain != 0)
    {
        flag = 0;

        for(i = 0; i < n; i++)
        {
            if(at[i] <= time && rt_bt[i] > 0)
            {
                // Response Time
                if(rt[i] == -1)
                {
                    rt[i] = time - at[i];
                }

                if(rt_bt[i] > tq)
                {
                    time = time + tq;
                    rt_bt[i] = rt_bt[i] - tq;
                }
                else
                {
                    time = time + rt_bt[i];
                    rt_bt[i] = 0;

                    ct[i] = time;

                    tat[i] = ct[i] - at[i];
                    wt[i] = tat[i] - bt[i];

                    remain--;
                }

                flag = 1;
            }
        }

        // If no process is available
        if(flag == 0)
        {
            time++;
        }
    }

    // Output
    printf("\nP\tAT\tBT\tCT\tTAT\tWT\tRT\n");

    for(i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i], at[i], bt[i], ct[i],
               tat[i], wt[i], rt[i]);
    }

    return 0;
}






















/*
# Round Robin (RR) Scheduling — Short Explanation

## Theory

Round Robin is a **preemptive CPU scheduling algorithm**.

* Each process gets CPU for a fixed time called **Time Quantum (TQ)**.
* If process is not completed within TQ:

  * it goes back to ready queue.
* CPU executes processes in circular order.

Example:

```text
P1 → P2 → P3 → P1 → P2 ...
```

---

# Important Terms

| Term | Meaning         |
| ---- | --------------- |
| AT   | Arrival Time    |
| BT   | Burst Time      |
| CT   | Completion Time |
| TAT  | Turnaround Time |
| WT   | Waiting Time    |
| RT   | Response Time   |
| TQ   | Time Quantum    |

---

# Formulas

## Turnaround Time

TAT = CT - AT

## Waiting Time

WT = TAT - BT

## Response Time

RT = First\ CPU\ Allocation\ Time - AT

---

# Short Code Explanation

## 1. Input

User enters:

* Number of processes
* Arrival Time
* Burst Time
* Time Quantum

---

## 2. `rt_bt[]`

Stores Remaining Burst Time.

```c
rt_bt[i] = bt[i];
```

---

## 3. Main Logic

```c
while(remain != 0)
```

Runs until all processes finish.

---

## 4. Process Execution

```c
if(rt_bt[i] > tq)
```

If remaining BT is greater than TQ:

* execute only for TQ
* reduce remaining BT

Otherwise:

* process completes

---

## 5. Completion Time

```c
ct[i] = time;
```

Stores finishing time.

---

## 6. TAT and WT

```c
tat[i] = ct[i] - at[i];
wt[i] = tat[i] - bt[i];
```

---

# Advantages

* Fair scheduling
* No starvation
* Good response time

---

# Disadvantages

* Too many context switches
* Performance depends on Time Quantum

*/