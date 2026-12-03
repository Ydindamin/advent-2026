#include <stdlib.h>
#include <stdio.h>
#include <string.h>


int main() {

    int input_dims = 141;
    FILE *input_file = fopen("input.txt", "r");
    // int input_dims = 7;
    // FILE *input_file = fopen("test_input1.txt", "r");
    // int input_dims = 5;
    // FILE *input_file = fopen("test_input2.txt", "r");
    if (input_file==NULL) {
        perror("Error opening input file. Make sure 'input.txt' exists in working directory.");
        return 1;
    }

    // char map[142][143];
    // char buffer[143];
    char map[input_dims][input_dims+2];
    char buffer[input_dims+2];
    int line = 0;
    while (fgets(buffer, sizeof(buffer), input_file) != NULL) {
        // printf("line %d: %s", line, buffer);  // DEBUG
        strcpy(map[line], buffer);
        // printf("%s", map[line]);  // DEBUG
        line++;
    }
    fclose(input_file);


    int squares_count = 0;
    int check_count = 0;
    for (int i=0; i<input_dims; i++) {
        for (int j=0; j<input_dims; j++) {
            if (map[i][j] == '#') {
                // int max_square_size = (i > j) ? (input_dims-1)-i : (input_dims-1)-j;
                int max_square_size = (i > j) ? (input_dims)-i : (input_dims)-j;
                for (int k=1; k<max_square_size; k++) {
                    check_count++;
                    if (map[i][j+k] == '#' && map[i+k][j] == '#' && map[i+k][j+k] == '#') {
                        squares_count++;
                        // printf("Square %d located: (row=%d,col=%d,dim=%d)\n", squares_count, i, j, k);
                        // // DEBUG:                        
                        // for (int l=0; l<=k; l++) {
                        //     for (int m=0; m<=k; m++) {
                        //         printf("%c", map[i+l][j+m]);
                        //     }
                        //     printf("\n");
                        // }
                        // printf("\n");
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

    // squares_count = 0;
    // check_count = 0;
    // for (int i=0; i<input_dims; i++) {  // i=ROW
    //     for (int j=0; j<input_dims; j++) {  // j=COLUMN
    //         if (map[i][j] == '#') {
    //             // int max_square_size = (i > j) ? (input_dims-1)-i : (input_dims-1)-j;
    //             int max_square_size = (i > j) ? (input_dims)-i : (input_dims)-j;
    //             for (int k=1; k<max_square_size; k++) {  // k=SIDE LENGTH
    //                 // for (int l=0; l<(k-1); l++) {  // l=ROTATION
    //                 for (int l=0; l<k; l++) {  // l=ROTATION
    //                     check_count++;
    //                     // if ((j>=l) && map[i+l][(j+k)-l] == '#' && map[(i+k)-l][j-l] == '#' && map[i+k][(j+k)-(2*l)] == '#') {
    //                     if ((j>=l) && map[i+l][(j+k)-l] == '#' && map[(i+k)-l][j-l] == '#' && map[i+k][(j+k)-l] == '#') {
    //                         squares_count++;
    //                         printf("Square %d located: (row=%d,col=%d,dim=%d,rot=%d)\n", squares_count, i, j, k, l);
    //                         // if (l>0) printf("Square %d located: (row=%d,col=%d,dim=%d,rot=%d)\n", squares_count, i, j, k, l);
    //                     }
    //                 }
    //             }
    //         }
    //     }
    // }

    squares_count = 0;
    check_count = 0;
    for (int i=0; i<input_dims; i++) {  // i=ROW
        for (int j=0; j<input_dims; j++) {  // j=COLUMN
            if (map[i][j] == '#') {
                // int max_square_size = (i > j) ? (input_dims)-i : (input_dims)-j;
                int max_square_size = input_dims-i;
                for (int k=1; k<=max_square_size; k++) {  // k=SIDE LENGTH
                    for (int l=0; l<k; l++) {  // l=ROTATION
                        check_count++;
                        // printf("[%d,%d,%d,%d]\n", i,j,k,l);  // DEBUG
                        //           (map[i][j+k] == '#'       && map[i+k][j] == '#'       && map[i+k][j+k] == '#')
                        // if ((j>=l) && map[i+l][j+k-l] == '#' && map[i+k-l][j-l] == '#' && map[i][(j+k)-(2*l)] == '#') {
                        // if ((j>=l) && map[i+l][(j+k)-l] == '#' && map[(i+k)-l][j-l] == '#' && map[i+k][(j+k)-(2*l)] == '#') {
                        if ((l<=j) && (((j+k)-l)<=input_dims) && map[i+l][(j+k)-l] == '#' && map[(i+k)-l][j-l] == '#' && map[i+k][(j+k)-(2*l)] == '#') {
                            squares_count++;
                            printf("Square %d located: (row=%d,col=%d,dim=%d,rot=%d)\n", squares_count, i, j, k, l);
                            // // DEBUG:    
                            // if (l>0) {
                            //     for (int m=0; m<=k; m++) {
                            //         for (int n=0; n<=k; n++) {
                            //             printf("%c", map[i+m][(j-l)+n]);
                            //         }
                            //         printf("\n");
                            //     }
                            //     printf("\n");
                            // }
                        }
                    }
                }
            }
        }
    }
    printf("\nPART TWO: TOTAL SQUARES FOUND = %d\n\n", squares_count);
}