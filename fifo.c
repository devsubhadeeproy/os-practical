#include <stdio.h>
int main()
{
    int pages[100], frames[10];
    int n, f;
    int i, j, k = 0;
    int pageFaults = 0, pageHits = 0;
    int found;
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
            frames[k] = pages[i];
            k = (k + 1) % f;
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