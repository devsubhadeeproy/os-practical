
#include <stdio.h>

int main()
{
    int pages[100], frames[10];
    int n, f;
    int i, j, k;
    int found, pos;
    int oldest;
    int pageFaults = 0, pageHits = 0;

    printf("Enter number of pages: ");
    scanf("%d", &n);

    printf("Enter reference string:\n");
    for (i = 0; i < n; i++)
        scanf("%d", &pages[i]);

    printf("Enter number of frames: ");
    scanf("%d", &f);

    for (i = 0; i < f; i++)
        frames[i] = -1;

    printf("\nPage\tFrames\t\tStatus\n");

    for (i = 0; i < n; i++)
    {
        found = 0;

        /* Check for page hit */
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

            /* If no empty frame, find LRU page */
            if (pos == -1)
            {
                oldest = i;
                pos = 0;

                for (j = 0; j < f; j++)
                {
                    for (k = i - 1; k >= 0; k--)
                    {
                        if (frames[j] == pages[k])
                        {
                            if (k < oldest)
                            {
                                oldest = k;
                                pos = j;
                            }

                            break;
                        }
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

    printf("\nTotal Page Faults = %d\n", pageFaults);
    printf("Total Page Hits = %d\n", pageHits);

    return 0;
}
