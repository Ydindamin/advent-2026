#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define INPUT_FILENAME "input.txt"
#define BUFFER_LENGTH 48
#define INPUT_LINES 999
#define MAX_PASSES 9999

#define DEBUG_MAIN 0
#define DEBUG_PARSE_FILE 1
#define DEBUG_PARSE_FILE_FULL 0
#define DEBUG_GET_NUMS 0
#define DEBUG_PLACE_ERROR 0
#define DEBUG_INITIAL_PLACE 0
#define DEBUG_SUCCESSIVE_PASSES 0
#define DEBUG_PLACED_SUCCESSIVE 1
#define DEBUG_PLACED_EXTRAPOLATIVE 1
#define DEBUG_EXTRAPOLATIVE 0
#define DEBUG_EXTRAPOLATIVE_NEW 0
#define DEBUG_UNPLACED_POINTS 1
#define DEBUG_FIND_X 0
#define DEBUG_FIND_X_DETAIL 0
#define DEBUG_PRINT_FINAL 1


typedef enum Instruction {
    NONE,
    AT,
    BETWEEN,
    FROM
} Instruction;

typedef struct Point {
    struct Point* doppel;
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
void get_numbers_from_token(int* numbers, char* token);
Point* get_placed_point(Point** list, int to_index, char* name);
void get_midpoint_from_points(int* midpoint_coords, Point* A, Point* B);
bool check_coords_for_point(Point** point_list, int num_points, int X, int Y);
int parse_file_lines(char** dest_list, char* filename, int max_lines, int buffer_len);
void pretty_print_points(Point** point_list, int num_points);
bool place_point_at_coords(Point** point_list, int index, int target_X, int target_Y);
bool establish_new_point(Point*** list_ptr, int* num_points, char* new_name, int new_X_coord, int new_Y_coord);
int make_point_list(Point** dest_list, char** src_list, int line_count, int* shovel_coords, int* max_magnitude);
int point_list_pass(Point** point_list, int point_count, int* shovel_coords, int* max_magnitude);
int extrapolate_pass(Point*** point_list, int* num_points);
bool hunt_X(Point** point_list, int num_points);
void find_big_X(Point** point_list, int num_points, int max_magnitude, int* center_X_coords);
int check_big_X(Point** point_list, int num_points, int A_x, int A_y, int B_x, int B_y);


void initialize_blank_point(Point* target) {
    target->doppel = NULL;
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

void get_numbers_from_token(int* numbers, char* token) {
    char* split = strchr(token, ',');
    if (DEBUG_GET_NUMS) { printf("token=\"%s\"\n", token); }
    numbers[0] = strtol(token, &split, 10);
    if (DEBUG_GET_NUMS) { printf("\tNUM[0]: %d\n", numbers[0]); }
    numbers[1] = strtol(split+1, NULL, 10);
    if (DEBUG_GET_NUMS) { printf("\tNUM[1]: %d\n", numbers[1]); }
    return;
}

Point* get_placed_point(Point** list, int to_index, char* target_name) {
    for (int i=0; i<to_index; i++) { if (strcmp(list[i]->name, target_name) == 0 && list[i]->is_placed)  { return list[i]; } }
    return NULL;
}

void get_midpoint_from_points(int* midpoint_coords, Point* A, Point* B) {
    midpoint_coords[0] = (int)((A->X + B->X) / 2);
    midpoint_coords[1] = (int)((A->Y + B->Y) / 2);
}

bool check_coords_for_point(Point** point_list, int num_points, int target_X, int target_Y) {
    for (int i=0; i<num_points; i++) {
        if (!point_list[i]->is_placed) { continue; }
        if (point_list[i]->X == target_X && point_list[i]->Y == target_Y) { return true; }
    }
    return false;
}

int parse_file_lines(char** dest_list, char* filename, int max_lines, int buffer_len) {
    if (DEBUG_PARSE_FILE) { printf("parsing file...\n"); }
    int line = 0;
    char* buffer = malloc(sizeof(char) * buffer_len);
    strncpy(buffer, "\0", 1);
    if (DEBUG_PARSE_FILE_FULL) { printf("\nbuffer instantiated.\n"); }

    FILE* input_file = fopen(filename, "r");
    if (input_file==NULL) {
        perror("ERROR: COULD NOT OPEN INPUT FILE!\nENSURE FILENAME EXISTS IN WORKING DIRECTORY\n\n");
        free(buffer);
        return -1;
    }

    if (DEBUG_PARSE_FILE_FULL) { printf("Parsing input file lines...\n"); }
    while (fgets(buffer, buffer_len, input_file) != NULL && line < max_lines) {
        dest_list[line] = malloc(sizeof(char) * (strlen(buffer)));
        snprintf(dest_list[line], strlen(buffer), "%s", buffer);
        if (max_lines < 1000) { if (DEBUG_PARSE_FILE_FULL) { printf("line%03d=\"%s\"\n", line, dest_list[line]); } }
        else { if (DEBUG_PARSE_FILE_FULL) { printf("line%04d=\"%s\"\n", line, dest_list[line]); } }
        line++;
    }
    if (DEBUG_PARSE_FILE) { printf("...parsed %d lines from input file.\n", (line)); }

    free(buffer);
    return line;
}

void pretty_print_points(Point** point_list, int num_points) {
    int points_placed = 0;
    int points_unplaced = 0;
    for (int i=0; i<num_points; i++) {

        char placed[6] = "false\0";
        if (point_list[i]->is_placed) {
            sprintf(placed, "TRUE\0");
            points_placed++;
        } else { points_unplaced++; }
        printf("i=%d:\tplaced=%s (%d,%d)", i, placed, point_list[i]->X, point_list[i]->Y);
        if (point_list[i]->X == 0 || point_list[i]->Y == 0) { printf("\t "); }
        else {
            if (point_list[i]->X <= 9999) { printf(" "); }
            if (point_list[i]->Y <= 9999) { printf(" "); }
        }

        printf(" name=%s\t", point_list[i]->name);

        char instruction[8] = "NONE\0";
        switch (point_list[i]->instr) {
            case AT:
                strcpy(instruction, "AT\0");
                break;
            case FROM:
                strcpy(instruction, "FROM\0");
                break;
            case BETWEEN:
                strcpy(instruction, "BETWEEN\0");
                break;
        }
        printf("instr=%s\t", instruction);
        printf("rels=[%s, %s]\t", point_list[i]->rel_point1, point_list[i]->rel_point2);
        if (strlen(point_list[i]->rel_point1) + strlen(point_list[i]->rel_point2) <= 6) { printf("\t"); }
        printf("rel_coords=(%d,%d)\t", point_list[i]->rel_X, point_list[i]->rel_Y);
        printf("placement=(%d,%d)\n", point_list[i]->X, point_list[i]->Y);
    }
    printf("\n%d / %d points placed (%d unplaced)\n\n", points_placed, num_points, points_unplaced);
}

bool place_point_at_coords(Point** point_list, int index, int target_X, int target_Y) {
    if (point_list[index]->is_placed) {
        if (DEBUG_PLACE_ERROR) { printf("\nERROR: point_list[%d](%s)->is_placed=%d\n\n", index, point_list[index]->name, point_list[index]->is_placed); }
        return false;
    }
    point_list[index]->X = target_X;
    point_list[index]->Y = target_Y;
    point_list[index]->is_placed = true;
    return true;
}

bool establish_new_point(Point*** list_ptr, int* num_points, char* new_name, int new_X_coord, int new_Y_coord) {
    if (DEBUG_EXTRAPOLATIVE_NEW) { printf("\nreallocating list...\n"); }
    Point** temp_list = realloc(*list_ptr, sizeof(Point*) * (*num_points+1));
    if (temp_list == NULL) {
        printf("\nERROR: FAILED TO REALLOCATE LIST WHEN ESTABLISHING NEW POINT!\n");
        return false;
    }
    if (DEBUG_EXTRAPOLATIVE_NEW) { printf("...reallocated memory.\n"); }
    *list_ptr = temp_list;
    temp_list = NULL;
    (*list_ptr)[*num_points] = malloc(sizeof(Point));
    initialize_blank_point((*list_ptr)[*num_points]);
    strcpy((*list_ptr)[*num_points]->name, new_name);
    (*list_ptr)[*num_points]->X = new_X_coord;
    (*list_ptr)[*num_points]->Y = new_Y_coord;
    (*list_ptr)[*num_points]->is_placed = true;
    (*num_points)++;
    if (DEBUG_EXTRAPOLATIVE_NEW) { printf("new num_points value=%d\n", *num_points); }
    return true;
}

int make_point_list(Point** dest_list, char** src_list, int line_count, int* shovel_coords, int* max_magnitude) {
    int count = 0;
    int dep_count = 0; // DEBUG

    if (DEBUG_INITIAL_PLACE) { printf("enter main loop for %d iterations:\n", line_count); }
    for (int i=0; i<line_count; i++) {
        if (DEBUG_INITIAL_PLACE) { printf("\n%d:'%s'\n\tinitializing dest_list[%d]... ", i, src_list[i], i); }
        dest_list[i] = malloc(sizeof(Point));
        if (DEBUG_INITIAL_PLACE) { printf("initialized...\n"); }
        initialize_blank_point(dest_list[i]);
        dest_list[i]->instr = get_instruction_from_line(src_list[i]);
        if (DEBUG_INITIAL_PLACE) { printf("\tinstruction=%d  (0=NONE, 1=AT, 2=BETWEEN, 3=FROM)\n", dest_list[i]->instr); }

        char* token;
        token = strtok(src_list[i], " ");
        strcpy(dest_list[i]->name, token); // [NAME]
        if (DEBUG_INITIAL_PLACE) { printf("\tname='%s'\n", dest_list[i]->name); }
        int coordinates[2];
        switch (dest_list[i]->instr) {
            case AT:
                if (DEBUG_INITIAL_PLACE) { printf("\tentered 'AT' switch...\n"); }
                token = strtok(NULL, " "); // is
                if (DEBUG_INITIAL_PLACE) { printf("\t'%s'::'is'\n", token); }
                token = strtok(NULL, " "); // at
                if (DEBUG_INITIAL_PLACE) { printf("\t'%s'::'at'\n", token); }
                token = strtok(NULL, " "); // [X,Y]
                if (DEBUG_INITIAL_PLACE) { printf("\t'%s'::'[coords]'\n", token); }
                get_numbers_from_token(coordinates, token);
                dest_list[i]->X = coordinates[0];
                dest_list[i]->Y = coordinates[1];
                if (DEBUG_INITIAL_PLACE) { printf("\tcoordinates=(%d,%d)\n", dest_list[i]->X, dest_list[i]->Y); }
                dest_list[i]->is_placed = true;
                if (DEBUG_INITIAL_PLACE) { printf("\tis_placed=%d\n", dest_list[i]->is_placed); }
                count++;
                if (DEBUG_INITIAL_PLACE) { printf("\t\tplaced_count=%d\n", count); }
                if (abs(dest_list[i]->X) > *max_magnitude) { *max_magnitude = abs(dest_list[i]->X); }
                if (abs(dest_list[i]->Y) > *max_magnitude) { *max_magnitude = abs(dest_list[i]->Y); }
                if (strcmp(dest_list[i]->name, "SHOVEL") == 0) {
                    shovel_coords[0] = dest_list[i]->X;
                    shovel_coords[1] = dest_list[i]->Y;
                }
                continue;
            case BETWEEN:
                if (DEBUG_INITIAL_PLACE) { printf("\tentered 'BETWEEN' switch...\n"); }
                token = strtok(NULL, " "); // is
                if (DEBUG_INITIAL_PLACE) { printf("\t'%s'::'is'\n", token); }
                token = strtok(NULL, " "); // between
                if (DEBUG_INITIAL_PLACE) { printf("\t'%s'::'between'\n", token); }
                token = strtok(NULL, " "); // [REL_POINT1]
                if (DEBUG_INITIAL_PLACE) { printf("\t'%s'::'[POINT1]'\n", token); }
                strcpy(dest_list[i]->rel_point1, token);
                if (DEBUG_INITIAL_PLACE) { printf("\trelative_point1='%s'\n", dest_list[i]->rel_point1); }
                token = strtok(NULL, " "); // and
                if (DEBUG_INITIAL_PLACE) { printf("\t'%s'::'and'\n", token); }
                token = strtok(NULL, " "); // [REL_POINT2]
                if (DEBUG_INITIAL_PLACE) { printf("\t'%s'::'[POINT2]'\n", token); }
                strcpy(dest_list[i]->rel_point2, token);
                if (DEBUG_INITIAL_PLACE) { printf("\trelative_point2='%s'\n", dest_list[i]->rel_point2); }
                Point* A = get_placed_point(dest_list, i, dest_list[i]->rel_point1);
                Point* B = get_placed_point(dest_list, i, dest_list[i]->rel_point2);
                if (A != NULL && B != NULL) {
                    if (DEBUG_INITIAL_PLACE) { printf("\tboth 'BETWEEN' points are placed!\n\tplacing new point...\n"); }
                    get_midpoint_from_points(coordinates, A, B);
                    dest_list[i]->X = coordinates[0];
                    dest_list[i]->Y = coordinates[1];
                    if (DEBUG_INITIAL_PLACE) {
                        printf("\t\tBetween %s:(%d,%d) AND %s:(%d,%d) = (%d,%d)\n", A->name, A->X, A->Y, B->name, B->X, B->Y, dest_list[i]->X, dest_list[i]->Y);
                    }
                    dest_list[i]->is_placed = true;
                    if (DEBUG_INITIAL_PLACE) { printf("\tis_placed=%d\n", dest_list[i]->is_placed); }
                    count++;
                    dep_count++; // DEBUG
                    if (DEBUG_INITIAL_PLACE) { printf("\t\tcount=%d\n", count); }
                    if (DEBUG_INITIAL_PLACE) { printf("\t\tdependent points placed: %d\n", dep_count); }
                    if (abs(dest_list[i]->X) > *max_magnitude) { *max_magnitude = abs(dest_list[i]->X); }
                    if (abs(dest_list[i]->Y) > *max_magnitude) { *max_magnitude = abs(dest_list[i]->Y); }
                    if (strcmp(dest_list[i]->name, "SHOVEL") == 0) {
                        shovel_coords[0] = dest_list[i]->X;
                        shovel_coords[1] = dest_list[i]->Y;
                    }
                } else {
                    if (DEBUG_INITIAL_PLACE) { printf("\trelative points not yet placed; skipping for now...\n"); }
                }
                continue;
            case FROM:
                if (DEBUG_INITIAL_PLACE) { printf("\tentered 'FROM' switch...\n"); }
                token = strtok(NULL, " "); // is
                if (DEBUG_INITIAL_PLACE) { printf("\t'%s'::'is'\n", token); }
                token = strtok(NULL, " "); // [REL_X,REL_Y]
                strcpy(dest_list[i]->rel_point1, token);
                if (DEBUG_INITIAL_PLACE) { printf("\tgetting numbers from '%s'\n", token); }
                get_numbers_from_token(coordinates, token);
                dest_list[i]->rel_X = coordinates[0];
                dest_list[i]->rel_Y = coordinates[1];
                if (DEBUG_INITIAL_PLACE) { printf("\trelative_coords=(%d,%d)\n", dest_list[i]->rel_X, dest_list[i]->rel_Y); }
                token = strtok(NULL, " "); // from
                if (DEBUG_INITIAL_PLACE) { printf("\t'%s'::'from'\n", token); }
                token = strtok(NULL, " "); // [REL_POINT1]
                strcpy(dest_list[i]->rel_point1, token);
                if (DEBUG_INITIAL_PLACE) { printf("\trelative_point='%s'\n", dest_list[i]->rel_point1); }
                Point* relative = get_placed_point(dest_list, i, dest_list[i]->rel_point1);
                if (relative != NULL) {
                    if (DEBUG_INITIAL_PLACE) { printf("\trelative_point already placed..."); }
                    dest_list[i]->X = relative->X + dest_list[i]->rel_X;
                    dest_list[i]->Y = relative->Y + dest_list[i]->rel_Y;
                    if (DEBUG_INITIAL_PLACE) { printf("\tfinal_coords=(%d,%d)\n", dest_list[i]->X, dest_list[i]->Y); }
                    dest_list[i]->is_placed = true;
                    if (DEBUG_INITIAL_PLACE) { printf("\tis_placed=%d\n", dest_list[i]->is_placed); }
                    count++;
                    dep_count++; // DEBUG
                    if (DEBUG_INITIAL_PLACE) { printf("\t\tcount=%d\n", count); }
                    if (DEBUG_INITIAL_PLACE) { printf("\t\tdependent points placed: %d\n", dep_count); }
                    if (abs(dest_list[i]->X) > *max_magnitude) { *max_magnitude = abs(dest_list[i]->X); }
                    if (abs(dest_list[i]->Y) > *max_magnitude) { *max_magnitude = abs(dest_list[i]->Y); }
                    if (strcmp(dest_list[i]->name, "SHOVEL") == 0) {
                        shovel_coords[0] = dest_list[i]->X;
                        shovel_coords[1] = dest_list[i]->Y;
                    }
                } else {
                    if (DEBUG_INITIAL_PLACE) { printf("\trelative point not yet placed; skipping for now...\n"); }
                }
                continue;
            default:
                printf("\nERROR: FELL THROUGH SWITCH IN MAKE_POINT_LIST: '%s", token);
                break;
        }
    }
    return count;
}

int point_list_pass(Point** point_list, int point_count, int* shovel_coords, int* max_magnitude) {
    int placed = 0;
    int coordinates[2] = {0, 0};

    if (DEBUG_SUCCESSIVE_PASSES) { printf("starting new pass...\n"); }
    for (int i=0; i<point_count; i++) {
        if (point_list[i]->is_placed) { continue; }
        Point* clone = get_placed_point(point_list, point_count, point_list[i]->name);
        if (clone != NULL) {
            point_list[i]->doppel = clone;
            point_list[i]->is_placed = clone->is_placed;
            point_list[i]->X = clone->X;
            point_list[i]->Y = clone->Y;
        }
        if (point_list[i]->is_placed) {
            placed++;
            continue;
        }
        switch (point_list[i]->instr) {
            case AT:
                printf("\nWARNING: POINT WITH 'AT' INSTR NOT MARKED AS PLACED: '%s' (i=%d)\n\n", point_list[i]->name, i);
                continue;
            case BETWEEN:
                Point* A = get_placed_point(point_list, point_count, point_list[i]->rel_point1);
                Point* B = get_placed_point(point_list, point_count, point_list[i]->rel_point2);
                if (A != NULL && B != NULL) {
                    get_midpoint_from_points(coordinates, A, B);
                    point_list[i]->X = coordinates[0];
                    point_list[i]->Y = coordinates[1];
                    point_list[i]->is_placed = true;
                    placed++;
                    if (DEBUG_SUCCESSIVE_PASSES) {
                        printf("\t\tBetween %s=(%d,%d) AND %s=(%d,%d) = (%d,%d)\n", A->name, A->X, A->Y, B->name, B->X, B->Y, point_list[i]->X, point_list[i]->Y);
                    }
                    if (abs(point_list[i]->X) > *max_magnitude) { *max_magnitude = abs(point_list[i]->X); }
                    if (abs(point_list[i]->Y) > *max_magnitude) { *max_magnitude = abs(point_list[i]->Y); }
                    if (strcmp(point_list[i]->name, "SHOVEL") == 0) {
                        shovel_coords[0] = point_list[i]->X;
                        shovel_coords[1] = point_list[i]->Y;
                    }
                }
                continue;
            case FROM:
                Point* relative = get_placed_point(point_list, point_count, point_list[i]->rel_point1);
                if (relative != NULL) {
                    point_list[i]->X = relative->X + point_list[i]->rel_X;
                    point_list[i]->Y = relative->Y + point_list[i]->rel_Y;
                    point_list[i]->is_placed = true;
                    placed++;
                    if (DEBUG_SUCCESSIVE_PASSES) { printf("\t%d, i=%d: placed new FROM (%d,%d) point '%s' at (%d,%d)\n", placed, i, point_list[i]->rel_X, point_list[i]->rel_Y, point_list[i]->name, point_list[i]->X, point_list[i]->Y); }
                    if (abs(point_list[i]->X) > *max_magnitude) { *max_magnitude = abs(point_list[i]->X); }
                    if (abs(point_list[i]->Y) > *max_magnitude) { *max_magnitude = abs(point_list[i]->Y); }
                    if (strcmp(point_list[i]->name, "SHOVEL") == 0) {
                        shovel_coords[0] = point_list[i]->X;
                        shovel_coords[1] = point_list[i]->Y;
                    }
                }
                continue;
            default:
                printf("\nERROR: FELL THROUGH SWITCH IN POINT_LIST_PASS[%d]: instr=%d\n\n", i, point_list[i]->instr);
                break;
        }
    }
    return placed;
}

int extrapolate_pass(Point*** point_list, int* num_points) {
    int placed = 0;
    for (int i=0; i<*num_points; i++) {
        if (DEBUG_EXTRAPOLATIVE) { printf("i=%d: '%s', is_placed=%d, instr=%d\n", i, (*point_list)[i]->name, (*point_list)[i]->is_placed, (*point_list)[i]->instr); }
        if ((!((*point_list)[i]->is_placed)) || ((*point_list)[i]->instr != BETWEEN)) {
            if (DEBUG_EXTRAPOLATIVE) { printf("\tskipping...\n"); }
            continue;
        }
        if (DEBUG_EXTRAPOLATIVE) { printf("\t%s: No skip\n", (*point_list)[i]->name); }
        Point* rel1 = get_placed_point((*point_list), *num_points, (*point_list)[i]->rel_point1);
        Point* rel2 = get_placed_point((*point_list), *num_points, (*point_list)[i]->rel_point2);
        if (rel1 != NULL && rel2 == NULL) { // rel1 XOR rel2 case 1
            if (DEBUG_EXTRAPOLATIVE) { printf("\trel1=%d(%s), rel2=%d(%s)\n", rel1, (*point_list)[i]->rel_point1, rel2, (*point_list)[i]->rel_point2); }
            if (DEBUG_EXTRAPOLATIVE) { printf("\tself-is_placed=%d; rel1=%s->is_placed=%d; rel2=NULL\n", (*point_list)[i]->is_placed, (*point_list)[i]->rel_point1, get_placed_point((*point_list), *num_points, (*point_list)[i]->rel_point1)->is_placed); }
            int index = -1;
            for (int j=0; j<*num_points; j++) {
                if (strcmp((*point_list)[j]->name, (*point_list)[i]->rel_point2) == 0) {
                    index = i;
                    if (DEBUG_EXTRAPOLATIVE) { printf("\t\tFound place target %s at index=%d\n", (*point_list)[j]->name, index); }
                    break;
                }
            }
            if (index == -1) {
                if (DEBUG_EXTRAPOLATIVE_NEW) { printf("\nINFO: FAILED TO FIND EXTRAPOLATED POINT %s->rel2 (%s) TO PLACE. CREATING NEW...\n", (*point_list)[i]->name, (*point_list)[i]->rel_point2); }
                Point* parent2 = get_placed_point(*point_list, *num_points, (*point_list)[i]->rel_point1);
                int X_diff = (*point_list)[i]->X - parent2->X;
                int Y_diff = (*point_list)[i]->Y - parent2->Y;
                int new_X = (*point_list)[i]->X + X_diff;
                int new_Y = (*point_list)[i]->Y + Y_diff;
                if (DEBUG_EXTRAPOLATIVE_NEW) {
                    printf("PARENT1 (SELF)=%s, (%d,%d)\n", (*point_list)[i]->name, (*point_list)[i]->X, (*point_list)[i]->Y);
                    printf("PARENT2=%s, (%d,%d)\n", parent2->name, parent2->X, parent2->Y);
                    printf("COORDS DIFF=(%d,%d)\n", X_diff, Y_diff);
                    printf("EXTRAPOLATED COORDS=(%d,%d)\n", new_X, new_Y);
                }
                if (DEBUG_EXTRAPOLATIVE_NEW) { printf("PLACING NEW POINT %s AT (%d,%d)!\n", (*point_list)[i]->rel_point2, new_X, new_Y); }
                establish_new_point(point_list, num_points, (*point_list)[i]->rel_point2, new_X, new_Y);
                Point* new_pt = get_placed_point(*point_list, *num_points, (*point_list)[i]->rel_point2);
                if (new_pt == NULL) {
                    printf("\nERROR: FAILED TO PLACE NEW POINT %s!\n\n", (*point_list)[i]->rel_point2);
                    continue;
                }
                new_pt->instr = FROM;
                strcpy(new_pt->rel_point1, (*point_list)[i]->name);
                new_pt->rel_X = X_diff;
                new_pt->rel_Y = Y_diff;
                if (DEBUG_PLACED_EXTRAPOLATIVE) {
                    printf("\t\tPOINT '%s' PLACED AT (%d,%d)!\n", new_pt->name, new_pt->X, new_pt->Y);
                }
                placed++;
                continue;
            }
            int X_dif = (*point_list)[i]->X - rel1->X;
            int Y_dif = (*point_list)[i]->Y - rel1->Y;
            if (DEBUG_EXTRAPOLATIVE) { printf("\t%s=(%d,%d); %s=(%d,%d)\n", (*point_list)[i]->name, (*point_list)[i]->X, (*point_list)[i]->Y, (*point_list)[i]->rel_point1, rel1->X, rel1->Y); }
            if (DEBUG_EXTRAPOLATIVE) { printf("\t\tattempting: %s=(%d,%d)...\n", (*point_list)[i]->rel_point2, (*point_list)[i]->X+X_dif, (*point_list)[i]->Y+Y_dif); }
            bool successful = place_point_at_coords((*point_list), index, (*point_list)[i]->X + X_dif, (*point_list)[i]->Y + Y_dif);
            if (successful) {
                printf("\tSUCCESS! Placed point %s at (%d,%d)\n", (*point_list)[i]->name, (*point_list)[i]->X+X_dif, (*point_list)[i]->Y+Y_dif);
                placed++;
            }
            else {
                if (DEBUG_EXTRAPOLATIVE) { printf("\nERROR: FAILED TO PLACE EXTRAPOLATED POINT %s at (%d,%d)\n\n", (*point_list)[i]->rel_point2, (*point_list)[i]->X+X_dif, (*point_list)[i]->Y+Y_dif); }
            }
            continue;
        }
        if (rel1 == NULL && rel2 != NULL) { // rel1 XOR rel2 case 2
            if (DEBUG_EXTRAPOLATIVE) { printf("\trel1=%d(%s), rel2=%d(%s)\n", rel1, (*point_list)[i]->rel_point1, rel2, (*point_list)[i]->rel_point2); }
            if (DEBUG_EXTRAPOLATIVE) { printf("\tself-is_placed=%d; rel1=NULL; rel2=%s->is_placed=%d\n", (*point_list)[i]->is_placed, (*point_list)[i]->rel_point2, get_placed_point(*point_list, *num_points, (*point_list)[i]->rel_point2)->is_placed); }
            int index = -1;
            for (int j=0; j<*num_points; j++) {
                if (strcmp((*point_list)[j]->name, (*point_list)[i]->rel_point1) == 0) {
                    index = i;
                    if (DEBUG_EXTRAPOLATIVE) { printf("\t\tFound place target %s at index=%d\n", (*point_list)[j]->name, index); }
                    break;
                }
            }
            if (index == -1) {
                if (DEBUG_EXTRAPOLATIVE) { printf("\nINFO: FAILED TO FIND EXTRAPOLATED POINT %s->rel1 (%s) TO PLACE! CREATING NEW...\n", (*point_list)[i]->name, (*point_list)[i]->rel_point1); }
                Point* parent1 = get_placed_point(*point_list, *num_points, (*point_list)[i]->rel_point2);
                int X_diff = (*point_list)[i]->X - parent1->X;
                int Y_diff = (*point_list)[i]->Y - parent1->Y;
                int new_X = (*point_list)[i]->X + X_diff;
                int new_Y = (*point_list)[i]->Y + Y_diff;
                if (DEBUG_EXTRAPOLATIVE_NEW) {
                    printf("PARENT1 (SELF)=%s, (%d,%d)\n", (*point_list)[i]->name, (*point_list)[i]->X, (*point_list)[i]->Y);
                    printf("PARENT2=%s, (%d,%d)\n", parent1->name, parent1->X, parent1->Y);
                    printf("COORDS DIFF=(%d,%d)\n", X_diff, Y_diff);
                    printf("EXTRAPOLATED COORDS=(%d,%d)\n", new_X, new_Y);
                }
                if (DEBUG_EXTRAPOLATIVE_NEW) { printf("PLACING NEW POINT %s AT (%d,%d)!\n", (*point_list)[i]->rel_point1, new_X, new_Y); }
                establish_new_point(point_list, num_points, (*point_list)[i]->rel_point1, new_X, new_Y);
                Point* new_pt = get_placed_point(*point_list, *num_points, (*point_list)[i]->rel_point1);
                if (new_pt == NULL) {
                    printf("\nERROR: FAILED TO PLACE NEW POINT %s!\n\n", (*point_list)[i]->rel_point1);
                    continue;
                }
                new_pt->instr = FROM;
                strcpy(new_pt->rel_point1, (*point_list)[i]->name);
                new_pt->rel_X = X_diff;
                new_pt->rel_Y = Y_diff;
                if (DEBUG_PLACED_EXTRAPOLATIVE) {
                    printf("\t\tPOINT '%s' PLACED AT (%d,%d)!\n", new_pt->name, new_pt->X, new_pt->Y);
                }
                placed++;
                continue;
            }
            int X_dif = (*point_list)[i]->X - rel2->X;
            int Y_dif = (*point_list)[i]->Y - rel2->Y;
            if (DEBUG_EXTRAPOLATIVE) { printf("\t%s=(%d,%d); %s=(%d,%d)\n", (*point_list)[i]->name, (*point_list)[i]->X, (*point_list)[i]->Y, (*point_list)[i]->rel_point2, rel2->X, rel2->Y); }
            if (DEBUG_EXTRAPOLATIVE) { printf("\t\tattempting: %s=(%d,%d)...\n", (*point_list)[i]->rel_point1, (*point_list)[i]->X+X_dif, (*point_list)[i]->Y+Y_dif); }
            bool successful = place_point_at_coords((*point_list), index, (*point_list)[i]->X + X_dif, (*point_list)[i]->Y + Y_dif);
            if (successful) {
                printf("\tSUCCESS! Placed point %s at (%d,%d)\n", (*point_list)[i]->name, (*point_list)[i]->X+X_dif, (*point_list)[i]->Y+Y_dif);
                placed++;
            }
            else {
                if (DEBUG_EXTRAPOLATIVE) { printf("\nERROR: FAILED TO PLACE EXTRAPOLATED POINT %s at (%d,%d)\n\n", (*point_list)[i]->name, (*point_list)[i]->X+X_dif, (*point_list)[i]->Y+Y_dif); }
            }
            continue;
        }
        if (DEBUG_EXTRAPOLATIVE) { printf("\tExtrapolation not possible; next...\n"); }
    }
    return placed;
}



int main() {
    if (DEBUG_MAIN) { printf("\nenter main.\n"); }
    char** instructions_list = malloc(sizeof(char*) * INPUT_LINES);
    if (DEBUG_MAIN) { printf("instantiated list.\n"); }
    int num_lines = parse_file_lines(instructions_list, INPUT_FILENAME, INPUT_LINES, BUFFER_LENGTH);
    if (DEBUG_MAIN) { printf("parsed lines from file (total:%d).\n", num_lines); }
    if (num_lines < 1)  {
        printf("ERROR: NUM_LINES<1.\n\n");
        free(instructions_list);
        return num_lines;
    }
    
    if (DEBUG_MAIN) { printf("allocating point list...\n"); }
    Point** point_list = malloc(sizeof(Point*) * num_lines);
    if (DEBUG_MAIN) { printf("building point list...\n"); }
    int shovel_coords[2] = {0, 0};
    int max_magnitude = 0;
    int points_placed = make_point_list(point_list, instructions_list, num_lines, shovel_coords, &max_magnitude);
    if (DEBUG_INITIAL_PLACE) { printf("\nFinished initial pass: placed %d points.\n", points_placed); } // DEBUG

    for (int i=0; i<num_lines; i++)  { free(instructions_list[i]); }
    if (DEBUG_MAIN) { printf("freed instructions_list lines...\n"); }
    free(instructions_list);
    if (DEBUG_MAIN) { printf("freed instructions_list...\n"); }

    int pass = 0;
    while (pass++ < MAX_PASSES && points_placed > 0) {
        points_placed = point_list_pass(point_list, num_lines, shovel_coords, &max_magnitude);
        if (DEBUG_PLACED_SUCCESSIVE) { printf("\n\tSuccessive pass %d: placed %d additional points.\n", pass, points_placed); }
        points_placed += extrapolate_pass(&point_list, &num_lines);
        if (DEBUG_PLACED_EXTRAPOLATIVE) { printf("\tExtrapolative pass %d: placed %d additional points.\n", pass, points_placed); }
    }
    if (DEBUG_PLACED_SUCCESSIVE || DEBUG_PLACED_EXTRAPOLATIVE) { printf("Zero additional points placed. Ceasing further passes.\n"); }

    if (DEBUG_UNPLACED_POINTS) {
        int unplaced = 0;
        for (int i=0; i<num_lines; i++) {
            if (!point_list[i]->is_placed) { unplaced++; }
        }
        printf("\nThere is still a total of %d unplaced points.\n\n", unplaced);
    }

    printf("\nPART ONE: SHOVEL COORDINATES=(%d,%d)\n\n", shovel_coords[0], shovel_coords[1]);

    // BEGIN PART 2:

    if (DEBUG_PRINT_FINAL) { pretty_print_points(point_list, num_lines); }

    // KEY INFO: "RHTC is between QNCRK and X"
    Point* RHTC = get_placed_point(point_list, num_lines, "RHTC");
    if (RHTC != NULL) { printf("\nRHTC PLACED: (%d,%d)!\n", RHTC->X, RHTC->Y);
    } else { printf("RHTC NOT PLACED.\n"); }
    Point* QNCRK = get_placed_point(point_list, num_lines, "QNCRK");
    if (QNCRK != NULL) { printf("QNCRK PLACED: (%d,%d)!\n", QNCRK->X, QNCRK->Y);
    } else { printf("QNCRK NOT PLACED.\n"); }
    Point* WFFG = get_placed_point(point_list, num_lines, "WFFG");
    if (WFFG != NULL) { printf("WFFG PLACED: (%d,%d)!\n", WFFG->X, WFFG->Y);
    } else { printf("WFFG NOT PLACED.\n"); }
    Point* JHM = get_placed_point(point_list, num_lines, "JHM");
    if (JHM != NULL) { printf("JHM PLACED: (%d,%d)!\n", JHM->X, JHM->Y);
    } else { printf("JHM NOT PLACED.\n"); }
    Point* GCJDCK = get_placed_point(point_list, num_lines, "GCJDCK");
    if (GCJDCK != NULL) { printf("GCJDCK PLACED: (%d,%d)!\n", GCJDCK->X, GCJDCK->Y);
    } else { printf("GCJDCK NOT PLACED.\n"); }
    Point* FSH = get_placed_point(point_list, num_lines, "FSH");
    if (FSH != NULL) { printf("FSH PLACED: (%d,%d)!\n", FSH->X, FSH->Y);
    } else { printf("FSH NOT PLACED.\n"); }
    Point* VWG = get_placed_point(point_list, num_lines, "VWG");
    if (VWG != NULL) { printf("VWG PLACED: (%d,%d)!\n", VWG->X, VWG->Y);
    } else { printf("VWG NOT PLACED.\n"); }
    Point* MCBSV = get_placed_point(point_list, num_lines, "MCBSV");
    if (MCBSV != NULL) { printf("MCBSV PLACED: (%d,%d)!\n", MCBSV->X, MCBSV->Y);
    } else { printf("MCBSV NOT PLACED.\n"); }
    Point* FCBHJS = get_placed_point(point_list, num_lines, "FCBHJS");
    if (FCBHJS != NULL) { printf("FCBHJS PLACED: (%d,%d)!\n", FCBHJS->X, FCBHJS->Y);
    } else { printf("FCBHJS NOT PLACED.\n"); }

    for (int i=0; i<num_lines; i++)  { free(point_list[i]); }
    if (DEBUG_MAIN) { printf("freed point_list items...\n"); }
    free(point_list);
    if (DEBUG_MAIN) { printf("freed point_list...\n"); }
    return 0;
}