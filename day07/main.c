#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define INPUT_FILENAME "input.txt"
#define BUFFER_LENGTH 48
#define INPUT_LINES 803


typedef enum Instruction {
    NONE,
    AT,
    BETWEEN,
    FROM
} Instruction;

typedef struct Point {
    bool is_placed;
    char name[8];
    Instruction instr;
    char rel_point1[8];
    char rel_point2[8];
    int rel_X;
    int rel_Y;
    int X;
    int Y;
} Point;


void initialize_blank_point(Point* target);
Instruction get_instruction_from_line(char* line);
int get_numbers_from_token(int* numbers, char* token);
Point* get_placed_point(Point** list, int to_index, char* name);
void get_midpoint_from_points(int* midpoint_coords, Point* A, Point* B);
int parse_file_lines(char** dest_list, char* filename, int max_lines, int buffer_len);
int make_point_list(Point** dest_list, char** src_list, int line_count, int buffer_len);


void initialize_blank_point(Point* target) {
    target->is_placed = false;
    strcpy(target->name, "\0");
    target->instr = NONE;
    strcpy(target->rel_point1, "\0");
    strcpy(target->rel_point1, "\0");
    target->rel_X = 0;
    target->rel_Y = 0;
    target->X = 0;
    target->Y = 0;
}

Instruction get_instruction_from_line(char* line) {
    char* result = strstr(line, "at");
    if (result != NULL) return AT;
    result = strstr(line, "between");
    if (result != NULL) return BETWEEN;
    result = strstr(line, "from");
    if (result != NULL) return FROM;
    printf("\nERROR: FOUND NO INSTRUCTION IN LINE: %s\n\n", line);
    return NONE;
}

int get_numbers_from_token(int* numbers, char* token) {
    int count = 0;
    char* tokentoken = strtok(token, ",");
    if (tokentoken == NULL) {
        printf("numbers[0] wasn't found in token '%s'!\n", token);
        numbers[0] = 0;
        numbers[1] = 0;
        return count;
    }
    int this_num = strtol(tokentoken, NULL, 10);
    if (this_num != 0) {
        numbers[0] = this_num;
        count++;
    }

    tokentoken = strtok(token, ",");
    if (tokentoken == NULL) {
        printf("numbers[1] wasn't found in token '%s'!\n", token);
        numbers[1] = 0;
        return count;
    }
    this_num = strtol(tokentoken, NULL, 10);
    if (this_num != 0) {
        numbers[0] = this_num;
        count++;
    }
    return count;
}

Point* get_placed_point(Point** list, int to_index, char* name) {
    for (int i=0; i<to_index; i++) {
        if (strcmp(list[i]->name, name) == 0) {
            if (list[i]->is_placed)  { return list[i]; }
            return NULL;
        }
    }
    return NULL;
}

void get_midpoint_from_points(int* midpoint_coords, Point* A, Point* B) {
    midpoint_coords[0] = (int)((A->X + B->X) / 2);
    midpoint_coords[1] = (int)((A->Y + B->Y) / 2);
}

int parse_file_lines(char** dest_list, char* filename, int max_lines, int buffer_len) {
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

    while (fgets(buffer, buffer_len, input_file) != NULL && line < max_lines) {
        dest_list[line] = malloc(sizeof(char) * (1+strlen(buffer))); // strlen(buffer) isnt n+1 because '\0' replaces trailing '\n'
        snprintf(dest_list[line], strlen(buffer), "%s", buffer);
        line++;
    }
    printf("\nCopied %d lines.\n", (line));

    free(buffer);
    return line;
}

int make_point_list(Point** dest_list, char** src_list, int line_count, int buffer_len) {
    // char current_line[buffer_len];
    int count = 0;

    for (int i=0; i<line_count; i++) {
        dest_list[i] = malloc(sizeof(Point));
        initialize_blank_point(dest_list[i]);
        dest_list[i]->instr = get_instruction_from_line(src_list[i]);

        char* token;
        token = strtok(src_list[i], " ");
        strcpy(dest_list[i]->name, token); // [NAME]
        int coordinates[2];
        switch (dest_list[i]->instr) {
            case AT:
                token = strtok(NULL, " "); // is
                token = strtok(NULL, " "); // at
                token = strtok(NULL, " "); // [X,Y]
                get_numbers_from_token(coordinates, token);
                dest_list[i]->X = coordinates[0];
                dest_list[i]->Y = coordinates[1];
                dest_list[i]->is_placed = true;
                count++;
                // break;
                continue;
            case BETWEEN:
                token = strtok(NULL, " "); // is
                token = strtok(NULL, " "); // between
                token = strtok(NULL, " "); // [REL_POINT1]
                strcpy(dest_list[i]->rel_point1, token);
                token = strtok(NULL, " "); // and
                token = strtok(NULL, " "); // [REL_POINT2]
                strcpy(dest_list[i]->rel_point2, token);
                Point* A = get_placed_point(dest_list, i, dest_list[i]->rel_point1);
                Point* B = get_placed_point(dest_list, i, dest_list[i]->rel_point2);
                if (A != NULL && B != NULL) {
                    get_midpoint_from_points(coordinates, A, B);
                    dest_list[i]->X = coordinates[0];
                    dest_list[i]->Y = coordinates[1];
                    dest_list[i]->is_placed = true;
                    count++;
                }
                // break;
                continue;
            case FROM:
                token = strtok(NULL, " "); // is
                token = strtok(NULL, " "); // [REL_X,REL_Y]
                strcpy(dest_list[i]->rel_point1, token);
                get_numbers_from_token(coordinates, token);
                dest_list[i]->rel_X = coordinates[0];
                dest_list[i]->rel_Y = coordinates[1];
                token = strtok(NULL, " "); // from
                token = strtok(NULL, " "); // [REL_POINT1]
                strcpy(dest_list[i]->rel_point1, token);
                Point* relative = get_placed_point(dest_list, i, dest_list[i]->rel_point1);
                if (relative != NULL) {
                    dest_list[i]->X = relative->X + dest_list[i]->rel_X;
                    dest_list[i]->Y = relative->Y + dest_list[i]->rel_Y;
                    dest_list[i]->is_placed = true;
                    count++;
                }
                // break;
                continue;
            default:
                printf("\nERROR: FELL THROUGH SWITCH IN MAKE_POINT_LIST: '%s", token);
                break;
        }
            // switch (j) {
            //     case 0:
            //         strcpy(dest_list[i]->name, token);
            //         token = strtok(src_list[i], " ");
            //         j++;
            //         continue;
            //     case 2:
            //         if (!isalpha(token[0])) {
            //             int point_numbers[2];
            //             if (get_numbers_from_token(point_numbers, token) < 2) {

            //             }
            //         }
            // }

            // char* result_pos = strcmp(token, "is");
            // if (result_pos != NULL) {
            //     j++;
            //     continue;
            // }
            // result_pos = strcmp(token, "between");
            // if (result_pos != NULL) {
            //     dest_list[i]->instr = BETWEEN;
            //     j++;
            //     continue;
            // }
            // result_pos = strcmp(token, "at");
            // if (result_pos != NULL) {
            //     dest_list[i]->instr = AT;
            //     j++;
            //     continue;
            // }
            // if (j == 1 && token[0] == '+' || token[0] == '-') {

            // }

            // j++;
        // }
        // dest_list[i] = new_point;
    }
}



int main() {
    // printf("\nenter main.\n");
    char** instructions_list = malloc(sizeof(char*) * INPUT_LINES);
    // printf("instantiated list.\n");
    int num_lines = parse_file_lines(instructions_list, INPUT_FILENAME, BUFFER_LENGTH, INPUT_LINES);
    // printf("parsed %d lines from file.\n", num_lines+1);
    if (num_lines < 0)  {
        printf("ERROR: NUM_LINES < 0.\n\n");
        free(instructions_list);
        return num_lines;
    }
    
    Point** point_list = malloc(sizeof(Point*) * num_lines);
    make_point_list(point_list, instructions_list, num_lines, BUFFER_LENGTH);

    return 0;
}