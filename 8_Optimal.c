#include<stdio.h>

int main()
{
    int pages[20], frames[10];
    int n, f, i, j, k;
    int fault = 0, hit = 0;
    int found;

    float hit_ratio, fault_ratio;

    printf("Enter number of pages: ");
    scanf("%d", &n);

    printf("Enter page reference string: ");

    for(i = 0; i < n; i++)
    {
        scanf("%d", &pages[i]);
    }

    printf("Enter number of frames: ");
    scanf("%d", &f);

    // Initialize frames
    for(i = 0; i < f; i++)
    {
        frames[i] = -1;
    }

    // Optimal Logic
    for(i = 0; i < n; i++)
    {
        found = 0;

        // Check page hit
        for(j = 0; j < f; j++)
        {
            if(frames[j] == pages[i])
            {
                found = 1;
                hit++;
                break;
            }
        }

        // Page Fault
        if(found == 0)
        {
            int pos = -1;
            int farthest = -1;

            // Find farthest future use
            for(j = 0; j < f; j++)
            {
                int next = -1;

                for(k = i + 1; k < n; k++)
                {
                    if(frames[j] == pages[k])
                    {
                        next = k;
                        break;
                    }
                }

                // Page never used again
                if(next == -1)
                {
                    pos = j;
                    break;
                }

                // Farthest future page
                if(next > farthest)
                {
                    farthest = next;
                    pos = j;
                }
            }

            // Replace page
            frames[pos] = pages[i];

            fault++;
        }

        // Print frames
        printf("\n");

        for(j = 0; j < f; j++)
        {
            printf("%d ", frames[j]);
        }
    }

    // Ratios
    hit_ratio = (float)hit / n;
    fault_ratio = (float)fault / n;

    printf("\n\nTotal Hits = %d", hit);
    printf("\nTotal Faults = %d", fault);

    printf("\nHit Ratio = %.2f", hit_ratio);
    printf("\nFault Ratio = %.2f", fault_ratio);

    return 0;
}











































/*
# Optimal Page Replacement — Short Explanation

## Theory

Optimal Page Replacement replaces:

> The page that will not be used for the longest time in future.

It gives:

* Minimum page faults
* Best possible performance

---

# Important Terms

| Term        | Meaning              |
| ----------- | -------------------- |
| Page        | Data block           |
| Frame       | Memory slot          |
| Hit         | Page already present |
| Fault       | Page not present     |
| Hit Ratio   | Hits / Total Pages   |
| Fault Ratio | Faults / Total Pages |

---

# Formulas

## Hit Ratio

Hit\ Ratio = \frac{Hits}{Total\ Pages}

---

## Fault Ratio

Fault\ Ratio = \frac{Faults}{Total\ Pages}

---

# Short Code Explanation

## 1. Input

User enters:

* Number of pages
* Page reference string
* Number of frames

---

# 2. Initialize Frames

```c id="z0l5sl"
frames[i] = -1;
```

Initially all frames are empty.

---

# 3. Check Page Hit

```c id="w5v2t0"
if(frames[j] == pages[i])
```

If page already exists:

* Hit occurs
* `hit++`

---

# 4. Page Fault

```c id="t0m1xz"
if(found == 0)
```

If page not present:

* Fault occurs
* Replace one page.

---

# 5. Find Future Use

```c id="v45n9j"
for(k = i + 1; k < n; k++)
```

Checks when current frame page will be used again.

---

# 6. Page Never Used Again

```c id="c7fy7v"
if(next == -1)
```

If page will never come again:

* replace it immediately.

---

# 7. Find Farthest Page

```c id="mql8di"
if(next > farthest)
```

Select page used farthest in future.

That page gets replaced.

---

# 8. Replace Page

```c id="62wq0f"
frames[pos] = pages[i];
```

Stores new page.

---

# 9. Ratios

## Hit Ratio

```c id="h4xmqy"
hit_ratio = (float)hit / n;
```

Hit\ Ratio = \frac{Hits}{Total\ Pages}

---

## Fault Ratio

```c id="0p4g6o"
fault_ratio = (float)fault / n;
```

Fault\ Ratio = \frac{Faults}{Total\ Pages}

---

# Example

## Pages

```text id="k19tzk"
7 0 1 2 0 3 0 4
```

## Frames = 3

Optimal replaces:

* Page used farthest in future.

Produces minimum faults.

---

# Advantages

* Minimum page faults
* Best performance

---

# Disadvantages

* Difficult to implement practically
* Future page references are unknown

*/