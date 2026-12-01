#include <stdlib.h>
#include <stdio.h>


// UNUSED
// int compare_ints(const void* first, const void* second) {
//     if (*(const int*)(first) == *(const int*)(second)) return 0;
//     if (*(const int*)(first) < *(const int*)(second)) return 1;
//     return -1;
// }

int compare_idxs(const void* first, const void* second) {
    if (((const int*)(first))[1] == ((const int*)(second))[1]) return 0;
    if (((const int*)(first))[1] < ((const int*)(second))[1]) return 1;
    return -1;
}


int main() {

    // try to open input file, exit on error
    FILE *input_file = fopen("input.txt", "r");
    if (input_file==NULL) {
        perror("Error opening input file. Make sure 'input.txt' file exists in working directory.");
        return 1;
    }

    // copy input numbers into array
    char buffer[32];
    int input_ids[2000];
    int i = 0;
    while (fgets(buffer, sizeof(buffer), input_file) != NULL) {
        input_ids[i] = atoi(buffer);
        i++;
    }
    // DEBUG: report total number of IDs
    // printf("copied %d IDs.\n", i);

    // close file
    fclose(input_file);

    // fill all other indices with -1
    for (int j=i; j<2000; j++) {
        input_ids[j] = -1;
    }

    // UNUSED
    // qsort(input_ids, 2000, sizeof(int), *compare_ints);

    int counts[1000][2];
    // initialize counts
    for (int i=0; i<1000; i++) {
        counts[i][0] = i;
        counts[i][1] = 0;
    }
    // count
    for (int i=0; i<2000; i++) {
        if (input_ids[i] == -1) continue;
        counts[input_ids[i]][1]++;
    }

    // sort the counts highest to lowest
    qsort(counts, 1000, sizeof(int)*2, *compare_idxs);
    
    printf("%s", "\n");

    // DEBUG: print sorted IDs w/ counts
    // for (int i=0; i<1000; i++) {
    //     printf("%d: %d\n", counts[i][0], counts[i][1]);
    // }

    printf("\n\nMOST COMMON 3 IDS ARE:\n%d: %d\n%d: %d\n%d: %d\n", counts[0][0], counts[0][1], counts[1][0], counts[1][1], counts[2][0], counts[2][1]);

    return 0;
}
