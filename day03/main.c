#include <stdlib.h>
#include <stdio.h>
#include <string.h>


int main() {

    FILE *input_file = fopen("input.txt", "r");
    if (input_file==NULL) {
        perror("Error opening input file. Make sure 'input.txt' exists in working directory.");
        return 1;
    }

    char map[142][143];
    char buffer[143];
    int line = 0;
    while (fgets(buffer, sizeof(buffer), input_file) != NULL) {
        strcpy(map[line], buffer);
        printf("%s", map[line]);  // DEBUG
        line++;
    }
    fclose(input_file);

    int squares_count = 0;
    int check_count = 0;
    for (int i=0; i<142; i++) {
        for (int j=0; j<142; j++) {
            if (map[i][j] == '#') {
                int max_square_size = (i > j) ? 141-i : 141-j;
                for (int k=1; k<max_square_size; k++) {
                    check_count++;
                    if (map[i][j+k] == '#' && map[i+k][j] == '#' && map[i+k][j+k] == '#') {
                        squares_count++;
                        printf("Square %d located: (row=%d,col=%d,dim=%d)\n", squares_count, i, j, k);
                    }
                }
            }
        }
    }
    printf("\nPART ONE: TOTAL SQUARES FOUND = %d\n\n", squares_count);

    // DEBUG/TEST:
    // int brute_force_number = 0;
    // for (int i=1; i<143; i++) {
    //     brute_force_number += i*i;
    // }
    // printf("Total number of checks: %d\nvs brute force #: %d (%.2f%% reduction)", check_count, brute_force_number, 100.0f*(1.0f-((float)check_count/(float)brute_force_number)));
}