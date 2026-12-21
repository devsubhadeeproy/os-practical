
#include <stdio.h>

int main()
{
    int pages[100], frames[10];
    int n, f;
    int i, j, k;
    int found, pos;
    int farthest, nextUse;
    int pageFaults = 0, pageHits = 0;

    printf("Enter number of pages: ");
    scanf("%d", &n);

    printf("Enter reference string:\n");
    for (i = 0; i < n; i++)
        scanf("%d", &pages[i]);

    printf("Enter number of frames: ");
    scanf("%d", &f);

    /* Initialize all frames as empty */
    for (i = 0; i < f; i++)
        frames[i] = -1;

    printf("\nPage\tFrames\t\tStatus\n");

    /* Process each page */
    for (i = 0; i < n; i++)
    {
        found = 0;

        /* Check whether page is already present */
        for (j = 0; j < f; j++)
        {
            if (frames[j] == pages[i])
            {
                found = 1;
                break;
            }
        }

        if (found)
        {
            pageHits++;

            printf("%d\t", pages[i]);

            for (j = 0; j < f; j++)
                printf("%d ", frames[j]);

            printf("\t\tHit\n");
        }
        else
        {
            /* Find empty frame */
            pos = -1;

            for (j = 0; j < f; j++)
            {
                if (frames[j] == -1)
                {
                    pos = j;
                    break;
                }
            }

            /* If all frames are full */
            if (pos == -1)
            {
                farthest = -1;
                pos = 0;

                for (j = 0; j < f; j++)
                {
                    nextUse = -1;

                    for (k = i + 1; k < n; k++)
                    {
                        if (frames[j] == pages[k])
                        {
                            nextUse = k;
                            break;
                        }
                    }

                    /* Page never used again */
                    if (nextUse == -1)
                    {
                        pos = j;
                        break;
                    }

                    /* Find page used farthest in future */
                    if (nextUse > farthest)
                    {
                        farthest = nextUse;
                        pos = j;
                    }
                }
            }

            /* Replace the page */
            frames[pos] = pages[i];
            pageFaults++;

            printf("%d\t", pages[i]);

            for (j = 0; j < f; j++)
                printf("%d ", frames[j]);

            printf("\t\tFault\n");
        }
    }

    /* Display final results */
    printf("\nTotal Page Faults = %d\n", pageFaults);
    printf("Total Page Hits = %d\n", pageHits);

    return 0;
}
