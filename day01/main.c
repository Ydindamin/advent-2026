#include <stdlib.h>
#include <stdio.h>


int compare_idxs(const void* first, const void* second) {
    if (((const int*)(first))[1] == ((const int*)(second))[1]) return 0;
    if (((const int*)(first))[1] < ((const int*)(second))[1]) return 1;
    return -1;
}


int main() {

    // try to open input file, exit on error
    FILE *input_file = fopen("input.txt", "r");
    if (input_file==NULL) {
        perror("Error opening input file. Make sure 'input.txt' exists in working directory.");
        return 1;
    }

    // copy input numbers into array
    char buffer[5]; // 5 = 3 digits + '\n' + '\0'
    int input_ids[2000]; // 2000 = arbitrary number larger than the length of the ID list
    int i = 0;
    while (fgets(buffer, sizeof(buffer), input_file) != NULL) {
        input_ids[i] = atoi(buffer);
        i++;
    }

    // close file
    fclose(input_file);

    // fill all other indices with -1
    for (int j=i; j<2000; j++) {
        input_ids[j] = -1;
    }

    int counts[1000][2];
    // NOTE: this array is sized to 1000 because IDs don't exceed 3 digits, so I'm assuming 0–999 are valid IDs.
    // Technically only 900 IDs are needed here, as strictly enforcing 3-digits allows only 100–999 as valid IDs, but we don't know if 0–99 are invalid, or just not present here.
    // Furthermore, applying an offset to convert ID<->index would make the code less readable and add a potential point of failure.
    // I could dynamically size the lists to only have as many indices as needed, but that is a lot of additional work for a relatively small reduction in memory requirement.

    // initialize counts
    for (int i=0; i<1000; i++) {
        counts[i][0] = i;
        counts[i][1] = 0;
    }
    // count IDs
    for (int i=0; i<2000; i++) {
        if (input_ids[i] == -1) continue;
        counts[input_ids[i]][1]++;
    }

    // sort the counts highest to lowest
    qsort(counts, 1000, sizeof(int)*2, *compare_idxs);

    printf("\n\n3 MOST COMMON IDS ARE:\n%d: %d\n%d: %d\n%d: %d\n", counts[0][0], counts[0][1], counts[1][0], counts[1][1], counts[2][0], counts[2][1]);

    // Part one goal: multiply the 3 most common IDs together
    int answer_one = counts[0][0]*counts[1][0]*counts[2][0];

    printf("PART ONE ANSWER = %d * %d * %d = %d\n", counts[0][0], counts[1][0], counts[2][0], answer_one);

    // start from the end of the list and look back for an ID with a nonzero count
    i = 999;
    while (counts[i][1] <= 0) {
        i--;
    }

    // least common IDs are the one we found and the two before it
    printf("\n\n3 LEAST COMMON IDS ARE:\n%d: %d\n%d: %d\n%d: %d\n", counts[i][0], counts[i][1], counts[i-1][0], counts[i-1][1], counts[i-2][0], counts[i-2][1]);

    // Part two goal: multiply the 3 least common IDs together
    int answer_two = counts[i][0]*counts[i-1][0]*counts[i-2][0];

    printf("PART TWO ANSWER = %d * %d * %d = %d\n", counts[i][0], counts[i-1][0], counts[i-2][0], answer_two);

    return 0;
}
