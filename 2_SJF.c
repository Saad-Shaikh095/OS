#include<stdio.h>

int main()
{
    int n, i, j;
    int at[10], bt[10], ct[10], tat[10], wt[10], p[10];
    int temp;

    printf("Enter number of processes: ");
    scanf("%d", &n);

    // Input
    for(i = 0; i < n; i++)
    {
        p[i] = i + 1;

        printf("Enter Arrival Time for P%d: ", p[i]);
        scanf("%d", &at[i]);

        printf("Enter Burst Time for P%d: ", p[i]);
        scanf("%d", &bt[i]);
    }

    // Sorting according to Burst Time
    for(i = 0; i < n - 1; i++)
    {
        for(j = i + 1; j < n; j++)
        {
            if(bt[i] > bt[j])
            {
                // Swap BT
                temp = bt[i];
                bt[i] = bt[j];
                bt[j] = temp;

                // Swap AT
                temp = at[i];
                at[i] = at[j];
                at[j] = temp;

                // Swap Process
                temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    // Completion Time
    ct[0] = at[0] + bt[0];

    for(i = 1; i < n; i++)
    {
        ct[i] = ct[i-1] + bt[i];
    }

    // TAT and WT
    for(i = 0; i < n; i++)
    {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
    }

    // Output
    printf("\nP\tAT\tBT\tCT\tTAT\tWT\n");

    for(i = 0; i < n; i++)
    {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i], at[i], bt[i],
               ct[i], tat[i], wt[i]);
    }

    return 0;
}








































/*
This program is an implementation of SJF (Shortest Job First) Scheduling Algorithm in C language.

In SJF:

The process with the smallest Burst Time (BT) executes first.
It is a non-preemptive scheduling algorithm.
Short jobs are completed before long jobs.
SJF Scheduling Theory
What is SJF?

SJF means:

“Process having minimum Burst Time gets CPU first.”

Example:

Process	BT
P1	6
P2	2
P3	4

Execution order:

P2 → P3 → P1

Because:

P2 has smallest BT
Then P3
Then P1
Important Terms
Term	Meaning
AT	Arrival Time
BT	Burst Time
CT	Completion Time
TAT	Turnaround Time
WT	Waiting Time
Formulas Used
Turnaround Time

TAT=CT−AT

Waiting Time

WT=TAT−BT

Line-by-Line Explanation
Header File
#include<stdio.h>

Used for:

printf()
scanf()
Main Function
int main()

Execution starts here.

Variable Declaration
int n, i, j;
int at[10], bt[10], ct[10], tat[10], wt[10], p[10];
int temp;
Arrays Meaning
Array	Purpose
at[]	Arrival Time
bt[]	Burst Time
ct[]	Completion Time
tat[]	Turnaround Time
wt[]	Waiting Time
p[]	Process numbers
Input Number of Processes
printf("Enter number of processes: ");
scanf("%d", &n);

User enters total number of processes.

Example:

3
Input Arrival Time and Burst Time
for(i = 0; i < n; i++)

Loop runs for each process.

Assign Process Number
p[i] = i + 1;

Creates:

P1
P2
P3
Input Arrival Time
printf("Enter Arrival Time for P%d: ", p[i]);
scanf("%d", &at[i]);
Input Burst Time
printf("Enter Burst Time for P%d: ", p[i]);
scanf("%d", &bt[i]);
Sorting According to Burst Time
for(i = 0; i < n - 1; i++)
{
    for(j = i + 1; j < n; j++)

Used for sorting.

Purpose:

Arrange processes in ascending order of BT.
Condition for Swapping
if(bt[i] > bt[j])

If first burst time is larger:

Swap processes.
Swap Burst Time
temp = bt[i];
bt[i] = bt[j];
bt[j] = temp;
Swap Arrival Time
temp = at[i];
at[i] = at[j];
at[j] = temp;

Important:

AT must stay connected with correct process.
Swap Process Number
temp = p[i];
p[i] = p[j];
p[j] = temp;

Maintains correct process names.

Completion Time Calculation
First Process
ct[0] = at[0] + bt[0];

First process finishes after:

AT+BT
Remaining Processes
for(i = 1; i < n; i++)
{
    ct[i] = ct[i-1] + bt[i];
}

Each process starts after previous process finishes.

Formula:

CT=Previous CT+Current BT
Turnaround Time
tat[i] = ct[i] - at[i];

TAT=CT−AT

Meaning:

Total time process stays in system.
Waiting Time
wt[i] = tat[i] - bt[i];

WT=TAT−BT

Meaning:

Time spent waiting in ready queue.
Output Section
printf("\nP\tAT\tBT\tCT\tTAT\tWT\n");

Prints headings.

Print Final Table
printf("P%d\t%d\t%d\t%d\t%d\t%d\n",

Displays:

Process
AT
BT
CT
TAT
WT
Example
Input
Process	AT	BT
P1	0	6
P2	1	2
P3	2	4
After Sorting by BT
Process	BT
P2	2
P3	4
P1	6

Execution order:

P2 → P3 → P1
Completion Time
Process	CT
P2	1 + 2 = 3
P3	3 + 4 = 7
P1	7 + 6 = 13
TAT Calculation
Process	Formula	TAT
P2	3 − 1	2
P3	7 − 2	5
P1	13 − 0	13
WT Calculation
Process	Formula	WT
P2	2 − 2	0
P3	5 − 4	1
P1	13 − 6	7
Advantages of SJF
Minimum average waiting time
Better than FCFS
Short processes complete quickly
Disadvantages of SJF
Long processes may starve
Difficult to know exact burst time beforehand
*/