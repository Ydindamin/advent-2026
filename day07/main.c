#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define INPUT_FILENAME "input.txt"
#define BUFFER_LENGTH 48
#define INPUT_LINES 803


int parse_file_lines(char** dest_list, int buffer_len, char* filename, int max_lines);


int parse_file_lines(char** dest_list, int buffer_len, char* filename, int max_lines) {
    // printf("parsing file.\n");
    int line = 0;
    char* buffer = malloc(sizeof(char) * buffer_len);
    strncpy(buffer, "\0", 1);
    // printf("buffer instantiated.\n");

    FILE* input_file = fopen(filename, "r");
    if (input_file==NULL) {
        perror("ERROR: COULD NOT OPEN INPUT FILE!\nENSURE FILENAME EXISTS IN WORKING DIRECTORY\n\n");
        free(buffer);
        return -1;
    }

    // printf("beginning line parsing loop.\n");
    while (fgets(buffer, buffer_len, input_file) != NULL && line < max_lines) {
        printf("line:%d  ", line);
        dest_list[line] = malloc(sizeof(char) * (1+strlen(buffer))); // strlen(buffer) isnt n+1 because '\0' replaces trailing '\n'
        char temp[1+strlen(buffer)];
        snprintf(temp, 1+strlen(buffer), "%s", buffer);
        printf("\tbuffer:\t\t%s (%d)\n", temp, strlen(temp));
        strncpy(dest_list[line], buffer, buffer_len);
        snprintf(dest_list[line], strlen(buffer), "%s", buffer);
        printf("\t\tdest_list[%d]:\t%s (%d)\n", line, dest_list[line], strlen(dest_list[line]));
        // for (int i=0; i<strlen(dest_list[line]); i++) {
        //     if (dest_list[line][i] == '\n') {
        //         printf("\n\n\nfound newline at [%d][%d]!\n\n\n", line, i);
        //         dest_list[line][i] == '\0';
        //     }
        // }
        line++;
    }
    printf("\nCopied %d lines.\n", (line+1));

    free(buffer);
    return line;
}



int main() {
    // printf("\nenter main.\n");
    char** instructions_list = malloc(sizeof(char*) * INPUT_LINES);
    // printf("instantiated list.\n");
    int num_lines = parse_file_lines(instructions_list, BUFFER_LENGTH, INPUT_FILENAME, INPUT_LINES);
    printf("parsed %d lines from file.\n", num_lines+1);
    if (num_lines < 0)  {
        printf("ERROR: NUM_LINES < 0.\n\n");
        free(instructions_list);
        return num_lines;
    }

    printf("\n");

    for (int i=0; i<num_lines; i++) {
        printf("%d:\t%s (%d)\n", i, instructions_list[i], strlen(instructions_list[i]));
        if (strlen(instructions_list[i]) == 0) {
            printf("EMPTY STRING FOUND!\n");
            for (int j=0; j<20; j++) {
                printf("\t%d: '%c'\n", j, instructions_list[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}