#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define DEBUG 0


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

    char map[input_dims][input_dims+2];
    char buffer[input_dims+2];
    int line = 0;
    while (fgets(buffer, sizeof(buffer), input_file) != NULL) {
        strcpy(map[line], buffer);
        line++;
    }
    fclose(input_file);


    int squares_count = 0;
    for (int i=0; i<input_dims; i++) {
        for (int j=0; j<input_dims; j++) {
            if (map[i][j] == '#') {
                int max_square_size = (i > j) ? (input_dims)-i : (input_dims)-j;
                for (int k=1; k<max_square_size; k++) {
                    if (map[i][j+k] == '#' && map[i+k][j] == '#' && map[i+k][j+k] == '#') {
                        squares_count++;
                        if (DEBUG) printf("Square %d located: (row=%d,col=%d,dim=%d)\n", squares_count, i, j, k);
                    }
                }
            }
        }
    }
    printf("\nPART ONE: TOTAL SQUARES FOUND = %d\n\n", squares_count);
    if (DEBUG) printf("\n");

    squares_count = 0;
    for (int i=0; i<input_dims; i++) {  // i=ROW
        for (int j=0; j<input_dims; j++) {  // j=COLUMN
            if (map[i][j] == '#') {
                int max_square_size = input_dims-i;
                for (int k=1; k<=max_square_size; k++) {  // k=SIDE LENGTH
                    for (int l=0; l<k; l++) {  // l=ROTATION
                        if ((l<=j) && (((j+k)-l)<=input_dims) && map[i+l][(j+k)-l] == '#' && map[(i+k)-l][j-l] == '#' && map[i+k][(j+k)-(2*l)] == '#') {
                            squares_count++;
                            if (DEBUG) printf("Square %d located: (row=%d,col=%d,dim=%d,rot=%d)\n", squares_count, i, j, k, l);
                        }
                    }
                }
            }
        }
    }
    printf("\nPART TWO: TOTAL SQUARES FOUND = %d\n\n", squares_count);

    return 0;
}