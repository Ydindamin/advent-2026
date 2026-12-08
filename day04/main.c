#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define INPUT_FILENAME "input.txt"
#define INPUT_LINES 3968
#define NUM_COLORS 6
#define MAX_BARCODE_LENGTH 8
#define BUFFER_LENGTH (MAX_BARCODE_LENGTH+2)

#define DEBUG_1 0               // parser buffer output
#define DEBUG_2 0               // instr. checker
#define DEBUG_3 0               // barcode characterization


int strip_buffer(char* buff, int buff_len) {
    bool end_reached = false;
    for (int i=0; i<buff_len; i++) {
        if (&(buff[i]) == NULL) return -1;
        if (end_reached) {
            buff[i] = '\0';
            continue;
        }
        if (buff[i] == '\n' || buff[i] == '\0') {
            buff[i] = '\0';
            end_reached = true;
        }
        if (i == buff_len-1) return 1;
    }
}

void clear_buffer(char* buff, int buff_length) {
    for (int i=0; i<buff_length; i++) buff[i] = '\0';
}

int count_unique_colors(char* barcode) {
    int barcode_len = strlen(barcode);
    int colors[6] = {0, 0, 0, 0, 0, 0}; // flags telling if roygbv (respectively) exists in barcode
    for (int i=0; i<barcode_len; i++) {
        switch (barcode[i]) {
            case 'r':
                colors[0] = 1;
                break;
            case 'o':
                colors[1] = 1;
                break;
            case 'y':
                colors[2] = 1;
                break;
            case 'g':
                colors[3] = 1;
                break;
            case 'b':
                colors[4] = 1;
                break;
            case 'v':
                colors[5] = 1;
                break;
        }
    }
    return colors[0]+colors[1]+colors[2]+colors[3]+colors[4]+colors[5];
}

char get_nth_color(char* barcode, int n) {
    if (barcode == NULL || n>6 || n>strlen(barcode)) return ' ';
    int count = 0;
    for (int i=0; i<strlen(barcode); i++) {
        if (&(barcode[i]) == NULL) return '#';
        if (barcode[i] != '?') {
            count++;
            if (count == n) return barcode[i];
        }
    }
    return '\0';
}

char get_nth_unique_color(char* barcode, int n) {
    if (barcode == NULL || n>6 || n>strlen(barcode)) return ' ';
    char colors[6] = "\0";
    int count = 0;
    for (int i=0; i<strlen(barcode); i++) {
        if (&(barcode[i]) == NULL) return '#';
        if (barcode[i] != '?') {
            if (NULL == strchr(colors, barcode[i])) {
                count++;
                sprintf(colors, "%s%c", colors, barcode[i]);
            }
            if (count == n) return barcode[i];
        }
    }
    return '\0';
}

bool check_instructions(char* instr, char* barcode) {
    if (strlen(instr)==0) {
        printf("ERROR: CHECKING W/ EMPTY INSTR!\n");
        return false;
    }
    int instr_len = strlen(instr);
    int barcode_len = strlen(barcode);
    char* test_string = malloc(sizeof(char) * (barcode_len+1));

    for (int i=0; i<barcode_len; i++) {
        test_string[i] = instr[i%instr_len];
    }
    
    bool instruction_ok = true;
    for (int i=0; i<barcode_len; i++) {
        if (barcode[i] != '?' && barcode[i] != test_string[i]) {
            instruction_ok = false;
            break;
        }
    }
    free(test_string);
    return instruction_ok;
}

void generate_instructions(char* barcode, char* instr) {
    int unique_colors = count_unique_colors(barcode);
    switch (unique_colors) {
        case 0:
            strcpy(instr, "r");
            return;
        case 1:
            sprintf(instr, "%c", get_nth_color(barcode, 1));
            return;
    }
    
    // allow ourselves to iterate through the colors via index
    char color_index[unique_colors];
    for (int i=1; i<=unique_colors; i++) {
        color_index[i-1] = get_nth_unique_color(barcode, i);
    }

    char* proto_instr = malloc(sizeof(char) * (1+MAX_BARCODE_LENGTH));
    sprintf(proto_instr, "%c", color_index[0]);
    int instr_indices[8] = {-1, -1, -1, -1, -1, -1, -1, -1};
    do {
        // increment
        instr_indices[0]++;
        for (int i=0; i<8; i++) {
            if (instr_indices[i] >= unique_colors) {
                if (i==7) {
                    printf("\nERROR: exhausted all possibilities...\n");
                    return;
                } 
                instr_indices[i] = 0;
                instr_indices[i+1]++;
            }
        }
        // assemble
        for (int i=0; i<8; i++) {
            if (instr_indices[i] == -1) {
                proto_instr[i] = '\0';
            }
            proto_instr[i] = color_index[instr_indices[i]];
        }
    } while (!check_instructions(proto_instr, barcode));
    strcpy(instr, proto_instr);
}

bool test_instr_len_n(const char* barcode, const int n) {
    if (n<1) {
        printf("ERROR: INVALID INSTR LENGTH! MUST BE >0\n");
        return false;
    }
    
    // printf("n=%d\n", n);
    int barcode_len = strlen(barcode);
    char* test_instr = malloc(sizeof(char) * (1+n));
    strcpy(test_instr, "\0");
    // printf("constructing test_instr...\n");
    for (int i=0; i<n; i++) {
        sprintf(test_instr, "%s%s", test_instr, "?");
    }
    // printf("test_instr=%s\n", test_instr);
        
    for (int i=0; i<barcode_len; i++) {
        if (barcode[i] != '?' && test_instr[i%n] != barcode[i]) {
            if (test_instr[i%n] == '?') {
                test_instr[i%n] = barcode[i];
                i = 0;
            } else return false;
        }
    }
    return true;
}


int main() {
    char* buffer = malloc(sizeof(char) * BUFFER_LENGTH);
    char** barcodes = malloc(sizeof(char*) * INPUT_LINES);
    FILE* input_file = fopen(INPUT_FILENAME, "r");
    if (input_file==NULL) {
        perror("Error opening input file. Make sure 'input.txt' exists in working directory.");
        return 1; // ERROR CODE 1: input file error
    }

    int line = 0;
    while (fgets(buffer, BUFFER_LENGTH, input_file) != NULL) {
        strip_buffer(buffer, BUFFER_LENGTH);
        if (DEBUG_1) printf("buffer%d=%s(%d)\n", line, buffer, strlen(buffer));
        barcodes[line] = malloc(sizeof(char) * (strlen(buffer)+1));
        strcpy(barcodes[line], buffer);
        if (DEBUG_1) printf("line%d=%s(%d)\n", line, barcodes[line], strlen(barcodes[line]));
        clear_buffer(buffer, BUFFER_LENGTH);
        line++;
    }
    free(buffer);
    fclose(input_file);
    printf("Copied %d barcodes.\n", line);
    
    int instr_total = 0;
    for (int i=0; i<line; i++) {
        // int barcode_len = strlen(barcodes[i]);
        char instr[MAX_BARCODE_LENGTH+1];
        strcpy(instr, "\0");
        
        // analyze_barcode(barcodes[i], instr);
        generate_instructions(barcodes[i], instr);

        instr_total += strlen(instr);
        if (strlen(instr) > 0 && DEBUG_2) printf("barcode%d=%s:  \tinstructions='%s'(%d instr, total=%d)\n", i, barcodes[i], instr, strlen(instr), instr_total);
        else if (strlen(instr) == 0 && DEBUG_2) {
            printf("\nERROR AT INDEX %d: instr length 0...\n\n", i);
        }
    }

    printf("\nPART ONE: INSTRUCTIONS PERFORMED = %d\n\n", instr_total);

    int megabarcode_length = 0;
    printf("counting characters...\n");
    for (int i=0; i<INPUT_LINES; i++) {
        megabarcode_length += strlen(barcodes[i]);
    }
    printf("(%d characters counted)\n", megabarcode_length);

    printf("combining barcodes...\n");
    char* megabarcode = malloc(sizeof(char) * (1+megabarcode_length));
    strcpy(megabarcode, "\0");
    for (int i=0; i<INPUT_LINES; i++) {
        sprintf(megabarcode, "%s%s", megabarcode, barcodes[i]);
        free(barcodes[i]);
    }
    free(barcodes);
    printf("...done.\n\n");

    // printf("%s", megabarcode);

    int instr_length = 1;
    while (instr_length <= megabarcode_length && !test_instr_len_n(megabarcode, instr_length)) {
        instr_length++;
        // printf("testing instr_length=%d / %d...\n", instr_length, megabarcode_length);
    }

    printf("\nPART TWO: INSTRUCTION LENGTH = %d\n\n", instr_length);

    free(megabarcode);
    return 0;
}